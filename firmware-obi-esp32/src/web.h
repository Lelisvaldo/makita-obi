// Site e API do Makita OBI (http://<ip>/). Faz o mesmo que o menu do aparelho.
#pragma once
#include "web_pagina.h"

extern WebServer server;
extern volatile uint32_t reiniciarWifiEm;
bool comandoLedsBateria(bool ligar);

void enviarJson(JsonDocument &d, int cod = 200) { String s; serializeJson(d, s); server.sendHeader("Cache-Control", "no-store"); server.send(cod, "application/json", s); }
void enviarOk(const char *msg = "ok") { JsonDocument d; d["ok"] = true; d["msg"] = msg; enviarJson(d); }
void enviarErro(const char *msg, int cod = 400) { JsonDocument d; d["ok"] = false; d["msg"] = msg; enviarJson(d, cod); }

void preencherBateria(JsonObject o, const Estado &e) {
    const BatteryData &b = e.b;
    o["presente"] = e.presente;
    if (!e.presente) return;
    o["modelo"] = b.model; o["travada"] = b.locked; o["cargas"] = b.chargeCount; o["fabricacao"] = b.mfgDate;
    o["capacidade"] = b.capacity; o["erro"] = b.errorCode; o["tensao"] = b.packVoltage;
    JsonArray c = o["celulas"].to<JsonArray>(); for (int i = 0; i < 5; i++) c.add(b.cellVoltage[i]);
    o["diferenca"] = b.cellDiff; o["tempCelulas"] = b.tempCell; o["tempMosfet"] = b.tempMosfet;
    o["carga"] = e.carga; o["saude"] = e.saude; o["romId"] = hexBytes(b.romId, 8); o["raw"] = hexBytes(b.raw, 32);
    o["lidaHaMs"] = millis() - e.lidaEm;
}

void apiEstado() {
    Estado e = copiaEstado();
    JsonDocument d;
    d["versao"] = MAKITA_OBI_VERSAO; d["ligadoMs"] = millis(); d["memoriaLivre"] = ESP.getFreeHeap();
    d["lendo"] = (bool)lendoAgora; d["leituras"] = e.leituras; d["falhas"] = e.falhas; d["horaValida"] = horaValida();
    preencherBateria(d["bateria"].to<JsonObject>(), e);
    JsonObject w = d["wifi"].to<JsonObject>();
    w["ligado"] = cfg.wifi; w["ssid"] = cfg.ssid; w["ip"] = ipTexto(); w["clientes"] = WiFi.softAPgetStationNum();
    JsonObject c = d["config"].to<JsonObject>();
    c["brilho"] = cfg.brilho; c["bipe"] = cfg.bipe; c["led"] = cfg.led; c["leitura"] = cfg.leitura; c["apagar"] = cfg.apagar; c["estilo"] = cfg.estilo;
    d["logSeq"] = reg.seq;
    enviarJson(d);
}

void apiLog() {
    uint32_t desde = server.hasArg("desde") ? server.arg("desde").toInt() : 0;
    JsonDocument d; JsonArray a = d["linhas"].to<JsonArray>();
    xSemaphoreTake(mtxLog, portMAX_DELAY);
    uint32_t ini = max(desde, reg.seq > LOG_LINHAS ? reg.seq - LOG_LINHAS : 0u);
    for (uint32_t i = ini; i < reg.seq; i++) a.add(reg.linhas[i % LOG_LINHAS]);
    d["seq"] = reg.seq;
    xSemaphoreGive(mtxLog);
    enviarJson(d);
}

void apiHistorico() {
    JsonDocument d; JsonArray a = d["itens"].to<JsonArray>();
    for (int i = 0; i < hist.n; i++) { JsonObject o = a.add<JsonObject>(); const ItemHist &h = hist.it[i];
        o["quando"] = h.quando; o["modelo"] = h.modelo; o["cargas"] = h.cargas; o["saude"] = h.saude; o["tensao"] = h.mv / 1000.0; o["romId"] = hexBytes(h.romId, 8); }
    enviarJson(d);
}

void apiBackups() {
    JsonDocument d; JsonArray a = d["itens"].to<JsonArray>();
    for (int i = 0; i < bkps.n; i++) { JsonObject o = a.add<JsonObject>(); const Backup &k = bkps.b[i];
        o["numero"] = k.numero; o["quando"] = k.quando; o["modelo"] = k.modelo; o["cargas"] = k.cargas; o["dados"] = hexBytes(k.dados, 40); }
    enviarJson(d);
}

void apiBaixarBackup() {
    int n = server.arg("numero").toInt();
    for (int i = 0; i < bkps.n; i++) if (bkps.b[i].numero == n) {
        String nome = "makita-obi-backup-" + String(n) + "-" + bkps.b[i].modelo + ".bin";
        server.sendHeader("Content-Disposition", "attachment; filename=\"" + nome + "\"");
        server.send_P(200, "application/octet-stream", (const char *)bkps.b[i].dados, 40);
        return;
    }
    enviarErro("backup não encontrado", 404);
}

void apiConfig() {
    auto u8 = [](const char *k, uint8_t &v, uint8_t mx) { if (server.hasArg(k)) { int x = server.arg(k).toInt(); if (x >= 0 && x <= mx) v = x; } };
    u8("brilho", cfg.brilho, 3); u8("bipe", cfg.bipe, 2); u8("leitura", cfg.leitura, 3); u8("apagar", cfg.apagar, 3); u8("estilo", cfg.estilo, 1);
    if (server.hasArg("led")) cfg.led = server.arg("led") == "1";
    salvarConfig(); ui::aplicarBrilho(); pedirLeitura();
    logf("Configurações alteradas pelo site");
    enviarOk("Salvo");
}

void apiWifi() {
    String ssid = server.arg("ssid"), senha = server.arg("senha"), ip = server.arg("ip");
    ssid.trim();
    if (ssid.length() < 1 || ssid.length() > 32) return enviarErro("Nome da rede: de 1 a 32 caracteres");
    if (senha.length() && (senha.length() < 8 || senha.length() > 63)) return enviarErro("Senha: de 8 a 63 caracteres");
    IPAddress novo; if (!novo.fromString(ip) || novo[0] == 0 || novo[3] == 0 || novo[3] == 255) return enviarErro("Endereço IP inválido");
    cfg.ssid = ssid; if (senha.length()) cfg.senha = senha; for (int i = 0; i < 4; i++) cfg.ip[i] = novo[i];
    if (server.hasArg("ligado")) cfg.wifi = server.arg("ligado") == "1";
    salvarConfig();
    logf("Wi-Fi alterado pelo site: %s em %s", cfg.ssid.c_str(), ipTexto().c_str());
    enviarOk("Salvo. O Wi-Fi vai reiniciar: conecte de novo na rede nova.");
    reiniciarWifiEm = millis() + 1500;
}

void iniciarWeb() {
    server.on("/", HTTP_GET, []() { server.sendHeader("Cache-Control", "no-store"); server.send_P(200, "text/html; charset=utf-8", PAGINA); });
    server.on("/api/estado", HTTP_GET, apiEstado);
    server.on("/api/log", HTTP_GET, apiLog);
    server.on("/api/ler", HTTP_POST, []() { pedirLeitura(); enviarOk("Lendo"); });
    server.on("/api/historico", HTTP_GET, apiHistorico);
    server.on("/api/historico/apagar", HTTP_POST, []() { apagarHist(); logf("Histórico apagado pelo site"); enviarOk("Histórico apagado"); });
    server.on("/api/backups", HTTP_GET, apiBackups);
    server.on("/api/backup", HTTP_POST, []() { uint16_t n = criarBackup(); if (n) { JsonDocument d; d["ok"] = true; d["numero"] = n; enviarJson(d); } else enviarErro("Sem bateria encaixada"); });
    server.on("/api/backup.bin", HTTP_GET, apiBaixarBackup);
    server.on("/api/config", HTTP_POST, apiConfig);
    server.on("/api/wifi", HTTP_POST, apiWifi);
    server.on("/api/leds", HTTP_POST, []() { if (!copiaEstado().presente) return enviarErro("Sem bateria encaixada"); bool l = server.arg("ligar") == "1"; comandoLedsBateria(l); ui::ledsBateria = l; enviarOk(l ? "LEDs acesos" : "LEDs apagados"); });
    server.on("/api/hora", HTTP_POST, []() {
        uint32_t t = server.arg("t").toInt();
        if (t > 1700000000) { bool antes = horaValida(); struct timeval tv = {(time_t)t, 0}; settimeofday(&tv, nullptr); if (!antes) logf("Hora acertada pelo navegador"); }
        enviarOk();
    });
    // Compatível com a versão anterior (e com o CONTRIBUTING.md)
    server.on("/api/read", HTTP_GET, []() { JsonDocument d; Estado e = copiaEstado(); preencherBateria(d.to<JsonObject>(), e); d["success"] = e.presente; enviarJson(d); });
    // Diagnóstico da linha: tensões no DATA/ENABLE e pulso de presença
    server.on("/api/diag", HTTP_GET, []() {
        xSemaphoreTake(mtxBus, portMAX_DELAY);
        pinMode(ENABLE_PIN, INPUT); pinMode(ONEWIRE_PIN, INPUT); delay(20);
        int mvData = analogReadMilliVolts(ONEWIRE_PIN), mvEn = analogReadMilliVolts(ENABLE_PIN);
        pinMode(ENABLE_PIN, OUTPUT); setEnable(true); delay(400);
        int mvDataEn = analogReadMilliVolts(ONEWIRE_PIN);
        pinMode(ONEWIRE_PIN, INPUT);   // volta o pino para digital depois do ADC
        int pres = 0; for (int i = 0; i < 5; i++) { pres += makita.reset(); delay(5); }
        setEnable(false);
        xSemaphoreGive(mtxBus);
        JsonDocument d; d["dataMv"] = mvData; d["enableMv"] = mvEn; d["dataMvComEnable"] = mvDataEn; d["presencas"] = pres; d["dataOk"] = mvData > 2500;
        enviarJson(d);
    });
    // Espelho da tela: 1024 bytes do buffer (8 faixas x 128 colunas, 1 bit por pixel, em pé)
    server.on("/api/tela", HTTP_GET, []() { server.sendHeader("Cache-Control", "no-store"); server.send_P(200, "application/octet-stream", (const char *)ui::oled.getBufferPtr(), 1024); });
    server.on("/api/tecla", HTTP_POST, []() {
        String k = server.arg("k");
        ui::Ev e = k == "mais" ? ui::GIRO_MAIS : k == "menos" ? ui::GIRO_MENOS : k == "aperta" ? ui::APERTA : k == "volta" ? ui::VOLTA : k == "confirma" ? ui::CONFIRMA : ui::NADA;
        if (e == ui::NADA) return enviarErro("tecla desconhecida");
        ui::teclaRemota(e); enviarOk();
    });
    server.onNotFound([]() { enviarErro("não encontrado", 404); });
    server.begin();
    logf("Site pronto na porta 80");
}

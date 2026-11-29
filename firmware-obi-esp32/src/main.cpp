/**
 * Makita OBI - leitor de baterias Makita 18V LXT (ESP32-C3 SuperMini)
 *
 * Baseado no obi-esp32 (appositeit, MIT), que por sua vez segue o
 * Open Battery Information (Martin Jansson, MIT).
 *
 * Hardware (ver LIGACAO-1 e LIGACAO-2 na raiz do projeto):
 * - GPIO3: DATA da bateria (conector laranja fio 2), 4K7 para 3,3 V
 * - GPIO4: ENABLE da bateria (conector laranja fio 6), 4K7 para 3,3 V
 * - Tela SH1106 em SDA 5 / SCL 6, giratório 20/21, PSH 8, BACK 2, CONFIRM 9
 * - LED bicolor: verde 7, vermelho 10. Buzzer: 0
 *
 * Esta versão SÓ LÊ a bateria. Nada é gravado nela.
 */
#include <Arduino.h>
#include <WiFi.h>
#include "esp_netif.h"
#include "dhcpserver/dhcpserver.h"
#include <WebServer.h>
#include <ArduinoJson.h>
#include "OneWire2.h"

#include "dados.h"
#include "config.h"
#include "armazem.h"

#ifndef ONEWIRE_PIN
#define ONEWIRE_PIN 3
#endif
#ifndef ENABLE_PIN
#define ENABLE_PIN 4
#endif

// Versão informada ao programa OBI do PC pela ponte serial
#define OBI_VERSION_MAJOR 1
#define OBI_VERSION_MINOR 0
#define OBI_VERSION_PATCH 0

#define SWAP_NIBBLES(x) (((x) & 0x0F) << 4 | ((x) & 0xF0) >> 4)

OneWire<ONEWIRE_PIN> makita;
WebServer server(80);

// ---------------- estado global ----------------
Estado estado;
SemaphoreHandle_t mtxEstado, mtxLog, mtxBus;
volatile bool lendoAgora = false;
Config cfg;
Registro reg;
Historico hist;
Backups bkps;
TaskHandle_t tarefaLeitura = nullptr;
volatile bool eventoNovaBateria = false, eventoSaiuBateria = false;

BatteryData lendo;   // usado só pela leitura, com mtxBus
bool chipF0513 = false;   // o modelo só respondeu pelo método antigo

void pedirLeitura() { if (tarefaLeitura) xTaskNotifyGive(tarefaLeitura); }
void setEnable(bool high);
bool comandoLedsBateria(bool ligar);
void agendarReinicioWifi();

#include "ui.h"
#include "web.h"

// ------------------------------------------------------------------
// Protocolo da bateria (OneWire modificado)
// ------------------------------------------------------------------
void setEnable(bool high) { digitalWrite(ENABLE_PIN, high ? HIGH : LOW); }

void triggerPower() { setEnable(false); delay(200); setEnable(true); delay(500); }

bool cmdAndRead33(byte *cmd, uint8_t cmd_len, byte *rsp, uint8_t rsp_len) {
    for (int retry = 0; retry < 3; retry++) {
        if (!makita.reset()) { triggerPower(); continue; }
        delayMicroseconds(310);
        makita.write(0x33);
        for (int i = 0; i < 8; i++) { delayMicroseconds(90); rsp[i] = makita.read(); }
        for (int i = 0; i < cmd_len; i++) { delayMicroseconds(90); makita.write(cmd[i]); }
        for (int i = 8; i < rsp_len + 8; i++) { delayMicroseconds(90); rsp[i] = makita.read(); }
        for (int i = 0; i < rsp_len + 8; i++) if (rsp[i] != 0xFF) return true;
    }
    memset(rsp, 0xFF, rsp_len + 8);
    return false;
}

bool cmdAndReadCC(byte *cmd, uint8_t cmd_len, byte *rsp, uint8_t rsp_len) {
    for (int retry = 0; retry < 3; retry++) {
        if (!makita.reset()) { triggerPower(); continue; }
        delayMicroseconds(310);
        makita.write(0xCC);
        for (int i = 0; i < cmd_len; i++) { delayMicroseconds(90); makita.write(cmd[i]); }
        for (int i = 0; i < rsp_len; i++) { delayMicroseconds(90); rsp[i] = makita.read(); }
        for (int i = 0; i < rsp_len; i++) if (rsp[i] != 0xFF) return true;
    }
    memset(rsp, 0xFF, rsp_len);
    return false;
}

// Bateria responde? (pulso de presença; a 1ª tentativa às vezes falha)
bool bateriaPresente() {
    setEnable(true); delay(400);
    pinMode(ONEWIRE_PIN, INPUT);
    for (int i = 0; i < 4; i++) { if (makita.reset()) return true; delay(5); }
    setEnable(false);
    return false;
}

bool readBatteryInfo() {
    byte rsp[48], rsp2[48];
    byte cmd[] = {0xAA, 0x00};
    setEnable(true); delay(400);
    // Lê duas vezes e só aceita se forem iguais (interferência troca bits sem dar erro)
    bool ok = false;
    for (int t = 0; t < 4 && !ok; t++) {
        if (!cmdAndRead33(cmd, 2, rsp, 40)) continue;
        if (!cmdAndRead33(cmd, 2, rsp2, 40)) continue;
        ok = memcmp(rsp, rsp2, 40) == 0;
    }
    if (ok) {
        memcpy(lendo.romId, rsp, 8);
        byte *msg = &rsp[8];
        memcpy(lendo.raw, msg, 32);
        snprintf(lendo.mfgDate, sizeof(lendo.mfgDate), "20%02d-%02d-%02d", lendo.romId[0], lendo.romId[1], lendo.romId[2]);
        uint16_t rawCount = ((uint16_t)SWAP_NIBBLES(msg[29])) | (((uint16_t)SWAP_NIBBLES(msg[28])) << 8);
        lendo.chargeCount = rawCount & 0x0FFF;
        lendo.locked = (msg[22] & 0x0F) > 0;
        lendo.errorCode = msg[21] & 0x0F;
        lendo.capacity = SWAP_NIBBLES(msg[16]) / 10.0f;   // byte 16 (o original lia o 18)
        lendo.valid = true;
    }
    setEnable(false);
    return ok;
}

bool readBatteryModel() {
    byte rsp[16];
    byte cmd[] = {0xDC, 0x0C};
    setEnable(true); delay(400);
    bool ok = cmdAndReadCC(cmd, 2, rsp, 10);
    if (ok && rsp[0] != 0xFF) {
        memcpy(lendo.model, rsp, 7); lendo.model[7] = '\0'; chipF0513 = false;
    } else {
        // Chip F0513 (baterias antigas)
        makita.reset(); delayMicroseconds(400); makita.write(0xCC); delayMicroseconds(90); makita.write(0x99); delay(400);
        makita.reset(); delayMicroseconds(400); makita.write(0x31); delayMicroseconds(90);
        byte b1 = makita.read(); delayMicroseconds(90); byte b0 = makita.read();
        ok = (b0 != 0xFF && b1 != 0xFF);
        if (ok) snprintf(lendo.model, sizeof(lendo.model), "BL%02X%02X", b1, b0);
        chipF0513 = ok;
    }
    setEnable(false);
    return ok;
}

bool readBatteryVoltages() {
    byte rsp[32], rsp2[32];
    byte cmd[] = {0xD7, 0x00, 0x00, 0xFF};
    setEnable(true); delay(400);
    // Lê duas vezes: tensões e temperaturas têm que bater (até 15 mV / 0,5 °C de diferença)
    auto palavra = [](const byte *r, int i) { return (int)((uint16_t)r[i] | ((uint16_t)r[i + 1] << 8)); };
    bool ok = false;
    for (int t = 0; t < 4 && !ok; t++) {
        if (!cmdAndReadCC(cmd, 4, rsp, 29) || rsp[0] == 0xFF) continue;
        if (!cmdAndReadCC(cmd, 4, rsp2, 29)) continue;
        ok = abs(palavra(rsp, 0) - palavra(rsp2, 0)) <= 40;
        for (int i = 2; i < 12 && ok; i += 2) ok = abs(palavra(rsp, i) - palavra(rsp2, i)) <= 15 && palavra(rsp, i) > 2000 && palavra(rsp, i) < 4500;
        for (int i = 14; i < 18 && ok; i += 2) ok = abs((int16_t)palavra(rsp, i) - (int16_t)palavra(rsp2, i)) <= 50;
    }
    if (ok) {
        lendo.packVoltage = ((uint16_t)rsp[0] | ((uint16_t)rsp[1] << 8)) / 1000.0f;
        float mx = 0, mn = 5;
        for (int i = 0; i < 5; i++) {
            float v = ((uint16_t)rsp[2 + i * 2] | ((uint16_t)rsp[3 + i * 2] << 8)) / 1000.0f;
            lendo.cellVoltage[i] = v; mx = max(mx, v); mn = min(mn, v);
        }
        lendo.cellDiff = mx - mn;
        lendo.tempCell = (int16_t)((int16_t)rsp[14] | ((int16_t)rsp[15] << 8)) / 100.0f;
        lendo.tempMosfet = (int16_t)((int16_t)rsp[16] | ((int16_t)rsp[17] << 8)) / 100.0f;
    } else if (chipF0513) {
        // Chip F0513 (só para quem respondeu o modelo pelo método antigo)
        byte vcmd[1]; ok = true;
        for (int i = 0; i < 5 && ok; i++) {
            vcmd[0] = 0x31 + i;
            if (cmdAndReadCC(vcmd, 1, rsp, 2)) lendo.cellVoltage[i] = ((uint16_t)rsp[0] | ((uint16_t)rsp[1] << 8)) / 1000.0f;
            else ok = false;
        }
        if (ok) {
            float s = 0, mx = 0, mn = 5;
            for (int i = 0; i < 5; i++) { s += lendo.cellVoltage[i]; mx = max(mx, lendo.cellVoltage[i]); mn = min(mn, lendo.cellVoltage[i]); }
            lendo.packVoltage = s; lendo.cellDiff = mx - mn;
            vcmd[0] = 0x52;
            if (cmdAndReadCC(vcmd, 1, rsp, 2)) { lendo.tempCell = ((uint16_t)rsp[0] | ((uint16_t)rsp[1] << 8)) / 100.0f; lendo.tempMosfet = 0; }
        }
    }
    setEnable(false);
    return ok;
}

// Teste dos LEDs da própria bateria (modo de teste; não grava na memória)
bool comandoLedsBateria(bool ligar) {
    xSemaphoreTake(mtxBus, portMAX_DELAY);
    setEnable(true); delay(400);
    byte rsp[32];
    byte c1[] = {0xD9, 0x96, 0xA5};
    bool ok = cmdAndRead33(c1, 3, rsp, 9);
    byte c2[] = {0xDA, (byte)(ligar ? 0x31 : 0x34)};
    ok = cmdAndRead33(c2, 2, rsp, 9) && ok;
    setEnable(false);
    xSemaphoreGive(mtxBus);
    logf("LEDs da bateria: %s (%s)", ligar ? "ligar" : "desligar", ok ? "ok" : "sem resposta");
    return ok;
}

// ------------------------------------------------------------------
// Tarefa de leitura: roda à parte para a tela e o site não travarem
// ------------------------------------------------------------------
void lerUmaVez() {
    lendoAgora = true;
    xSemaphoreTake(mtxBus, portMAX_DELAY);
    bool ok = false, vOk = false;
    memset(&lendo, 0, sizeof(lendo));
    if (bateriaPresente()) {
        ok = readBatteryInfo();
        if (ok) { readBatteryModel(); vOk = readBatteryVoltages(); }
    }
    xSemaphoreGive(mtxBus);
    // Tensões não conferiram nesta rodada: mantém as anteriores da mesma bateria
    if (ok && !vOk) {
        xSemaphoreTake(mtxEstado, portMAX_DELAY);
        if (estado.presente && memcmp(estado.b.romId, lendo.romId, 8) == 0) {
            lendo.packVoltage = estado.b.packVoltage; memcpy(lendo.cellVoltage, estado.b.cellVoltage, sizeof(lendo.cellVoltage));
            lendo.cellDiff = estado.b.cellDiff; lendo.tempCell = estado.b.tempCell; lendo.tempMosfet = estado.b.tempMosfet;
        }
        xSemaphoreGive(mtxEstado);
    }

    xSemaphoreTake(mtxEstado, portMAX_DELAY);
    bool antes = estado.presente;
    bool outra = ok && memcmp(estado.b.romId, lendo.romId, 8) != 0;
    if (ok) {
        estado.b = lendo;
        float media = 0; for (int i = 0; i < 5; i++) media += lendo.cellVoltage[i]; media /= 5;
        estado.carga = cargaPorTensao(media);
        estado.saude = calcularSaude(lendo);
        estado.lidaEm = millis(); estado.leituras++;
    } else if (antes) estado.falhas++;
    estado.presente = ok;
    Estado e = estado;
    xSemaphoreGive(mtxEstado);
    lendoAgora = false;

    if (ok && (!antes || outra)) {
        eventoNovaBateria = true;
        logf("Bateria encaixada: %s, %u cargas, %.2f V, saúde %u%%%s", e.b.model, e.b.chargeCount, e.b.packVoltage, e.saude,
             e.b.locked ? ", TRAVADA" : "");
        registrarHist(e);
    } else if (ok && hist.n && memcmp(hist.it[0].romId, e.b.romId, 8) == 0 &&
               (hist.it[0].saude != e.saude || hist.it[0].cargas != e.b.chargeCount)) {
        registrarHist(e);   // mesma bateria, dados mudaram: atualiza a entrada
    } else if (!ok && antes) {
        eventoSaiuBateria = true;
        logf("Bateria retirada");
    }
}

void tarefaLeitor(void *) {
    for (;;) {
        uint32_t ms = MS_LEITURA[cfg.leitura];
        // Sem bateria, procura a cada 1,5 s mesmo no modo manual
        if (!estado.presente) ms = 1500;
        ulTaskNotifyTake(pdTRUE, ms ? pdMS_TO_TICKS(ms) : portMAX_DELAY);
        lerUmaVez();
    }
}

// ------------------------------------------------------------------
// Wi-Fi (rede própria, sem rota de internet)
// ------------------------------------------------------------------
void iniciarWifi() {
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
    if (!cfg.wifi) { logf("Wi-Fi desligado"); return; }
    WiFi.mode(WIFI_AP);
    IPAddress ip(cfg.ip[0], cfg.ip[1], cfg.ip[2], cfg.ip[3]);
    WiFi.softAPConfig(ip, ip, IPAddress(255, 255, 255, 0));
    WiFi.softAP(cfg.ssid.c_str(), cfg.senha.c_str());
    // Não oferecer gateway: o PC/celular conectado continua com a internet dele
    esp_netif_t *nif = WiFi.AP.netif();
    esp_netif_dhcps_stop(nif);
    dhcps_offer_t semRota = 0;
    esp_netif_dhcps_option(nif, ESP_NETIF_OP_SET, ESP_NETIF_ROUTER_SOLICITATION_ADDRESS, &semRota, sizeof(semRota));
    esp_netif_dhcps_start(nif);
    logf("Wi-Fi %s em %s", cfg.ssid.c_str(), WiFi.softAPIP().toString().c_str());
}

volatile uint32_t reiniciarWifiEm = 0;   // agenda (para dar tempo de responder ao site)
void agendarReinicioWifi() { reiniciarWifiEm = millis() + 800; }

// ------------------------------------------------------------------
// Ponte serial do OBI original (programa do PC)
// ------------------------------------------------------------------
void processSerialCommand() {
    if (Serial.available() < 4) return;
    byte start = Serial.read();
    if (start != 0x01) return;
    byte len = Serial.read(), rsp_len = Serial.read(), cmd = Serial.read();
    byte data[255], rsp[255];
    for (int i = 0; i < len; i++) { uint32_t t0 = millis(); while (Serial.available() < 1) if (millis() - t0 > 500) return; data[i] = Serial.read(); }
    xSemaphoreTake(mtxBus, portMAX_DELAY);
    setEnable(true); delay(400);
    switch (cmd) {
        case 0x01: rsp[2] = OBI_VERSION_MAJOR; rsp[3] = OBI_VERSION_MINOR; rsp[4] = OBI_VERSION_PATCH; break;
        case 0x31: case 0x32:
            makita.reset(); delayMicroseconds(400); makita.write(0xCC); delayMicroseconds(90); makita.write(0x99); delay(400);
            makita.reset(); delayMicroseconds(400); makita.write(cmd); delayMicroseconds(90);
            rsp[3] = makita.read(); delayMicroseconds(90); rsp[2] = makita.read(); break;
        case 0x33: cmdAndRead33(data, len, &rsp[2], rsp_len); break;
        case 0xCC: cmdAndReadCC(data, len, &rsp[2], rsp_len); break;
        default: rsp_len = 0; break;
    }
    setEnable(false);
    xSemaphoreGive(mtxBus);
    rsp[0] = cmd; rsp[1] = rsp_len;
    Serial.write(rsp, rsp_len + 2);
}

// ------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    uint32_t t0 = millis(); while (!Serial && millis() - t0 < 1500) delay(10);
    setenv("TZ", "<-03>3", 1); tzset();   // horário de Brasília

    mtxEstado = xSemaphoreCreateMutex(); mtxLog = xSemaphoreCreateMutex(); mtxBus = xSemaphoreCreateMutex();

    // O DATA precisa ser GPIO digital: a OneWire mexe direto nos registradores (ESP32-C3)
    pinMode(ONEWIRE_PIN, INPUT);
    pinMode(ENABLE_PIN, OUTPUT); digitalWrite(ENABLE_PIN, LOW);

    carregarConfig(); carregarHist(); carregarBkp();
    ui::iniciar();
    logf("Makita OBI %s iniciando", MAKITA_OBI_VERSAO);

    ui::partida(0.35f, "Ligando o Wi-Fi");
    iniciarWifi();
    iniciarWeb();
    ui::partida(0.7f, "Procurando bateria");
    xTaskCreate(tarefaLeitor, "leitor", 6144, nullptr, 2, &tarefaLeitura);
    ui::partida(1.0f, "Pronto!");
    logf("Pronto");
}

void loop() {
    server.handleClient();
    processSerialCommand();
    ui::atualizar();
    if (reiniciarWifiEm && (int32_t)(millis() - reiniciarWifiEm) > 0) { reiniciarWifiEm = 0; iniciarWifi(); }
    delay(2);
}

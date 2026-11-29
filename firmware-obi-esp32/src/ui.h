// Tela OLED, menu, botões, giratório, LED e buzzer do Makita OBI.
// Layout igual às prévias aprovadas (previa/tela-oled.html e tela-inicial.html, versão F).
#pragma once
#include <Wire.h>
#include <U8g2lib.h>
#include "icones.h"
#include "qrcode.h"

extern volatile bool eventoNovaBateria, eventoSaiuBateria;
void pedirLeitura();
bool comandoLedsBateria(bool ligar);
void agendarReinicioWifi();

namespace ui {

// ---------------- pinos ----------------
constexpr int PIN_SDA = 5, PIN_SCL = 6;
constexpr int PIN_PSH = 8, PIN_BAK = 2, PIN_CON = 9, PIN_TRA = 20, PIN_TRB = 21;
constexpr int PIN_LED_VERDE = 7, PIN_LED_VERM = 10;   // conferido na bancada
constexpr int PIN_BUZ = 0;

U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

// ---------------- fontes (as mesmas das prévias) ----------------
#define F5 u8g2_font_5x8_tf
#define F6 u8g2_font_6x10_tf
#define B8 u8g2_font_helvB08_tf
#define B10 u8g2_font_helvB10_tf
#define B12 u8g2_font_helvB12_tf
#define B14 u8g2_font_helvB14_tf
#define L16 u8g2_font_logisoso16_tf
#define L22 u8g2_font_logisoso22_tf

// ---------------- desenho ----------------
int txt(const String &s, int x, int y, const uint8_t *f = F6, char al = 'l') {
    oled.setFont(f);
    int w = oled.getUTF8Width(s.c_str());
    if (al == 'c') x -= w / 2; else if (al == 'r') x -= w;
    oled.drawUTF8(x, y, s.c_str());
    return w;
}
int larg(const String &s, const uint8_t *f) { oled.setFont(f); return oled.getUTF8Width(s.c_str()); }
void icone(const uint16_t *ic, int x, int y, int e = 1) {
    for (int j = 0; j < 12; j++) for (int i = 0; i < 12; i++)
        if (ic[j] & (1 << (11 - i))) { if (e == 1) oled.drawPixel(x + i, y + j); else oled.drawBox(x + i * e, y + j * e, e, e); }
}
void badge(const String &s, int cx, int y) {
    int w = larg(s, B8) + 8;
    oled.drawRBox(cx - w / 2, y, w, 12, 3); oled.setDrawColor(0); txt(s, cx, y + 10, B8, 'c'); oled.setDrawColor(1);
}
void cabecalho(const uint16_t *ic, const String &s, const String &dir = "") {
    icone(ic, 1, 0); txt(s, 16, 10, B8);
    if (dir.length()) txt(dir, 127, 9, F5, 'r');
    oled.drawHLine(0, 13, 128);
}
// arco grosso: raios r0..r1, ângulos em radianos (0 = direita, sentido horário)
void arco(int cx, int cy, int r0, int r1, float a0, float a1) {
    if (a1 < a0) return;
    for (float a = a0; a <= a1; a += 0.02f) { float c = cosf(a), s = sinf(a);
        for (int r = r0; r <= r1; r++) oled.drawPixel(cx + lroundf(c * r), cy + lroundf(s * r)); }
}
void circulo(int cx, int cy, int r) { oled.drawCircle(cx, cy, r); }
float ease(float t) { t = constrain(t, 0.0f, 1.0f); return 1 - powf(1 - t, 3); }

// ---------------- entrada ----------------
volatile int giroBruto = 0; volatile uint8_t giroUlt = 0;
void IRAM_ATTR isrGiro() {
    uint8_t e = (digitalRead(PIN_TRA) << 1) | digitalRead(PIN_TRB);
    static const int8_t t[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
    giroBruto += t[(giroUlt << 2) | e]; giroUlt = e;
}
struct Botao { int pin; bool baixo = false; uint32_t desde = 0; bool longoUsado = false; };
Botao bPsh{PIN_PSH}, bBak{PIN_BAK}, bCon{PIN_CON};
enum Ev : uint8_t { NADA, GIRO_MAIS, GIRO_MENOS, APERTA, VOLTA, CONFIRMA };
uint32_t ultimaAcao = 0; bool dormindo = false;
// teclas enviadas pelo site (espelho da tela)
volatile Ev filaRemota[8]; volatile uint8_t filaIni = 0, filaFim = 0;
void teclaRemota(Ev e) { uint8_t n = (filaFim + 1) % 8; if (n != filaIni) { filaRemota[filaFim] = e; filaFim = n; } }

// ---------------- saídas ----------------
void led(bool verde, bool verm) { digitalWrite(PIN_LED_VERDE, verde); digitalWrite(PIN_LED_VERM, verm); }
void bipe(int f, int ms) { tone(PIN_BUZ, f, ms); }
void clique() { if (cfg.bipe == 0) bipe(3200, 4); }
void alertaOk() { if (cfg.bipe < 2) bipe(2500, 80); }
void alertaRuim() { if (cfg.bipe < 2) { bipe(800, 150); delay(200); bipe(800, 150); } }
void aplicarBrilho() { static const uint8_t c[] = {10, 60, 150, 255}; oled.setContrast(c[cfg.brilho]); }

// ---------------- telas ----------------
enum Tela : uint8_t { T_INICIAL, T_MENU, T_BATERIA, T_CELULAS, T_TEMPS, T_SAUDE, T_DETALHES, T_HIST, T_HIST_APAGAR,
                      T_FERR, T_BACKUP, T_BKP_VER, T_EMBREVE, T_LEDS, T_WIFI, T_WIFI_STATUS, T_EDITA_TXT, T_EDITA_IP,
                      T_CONFIG, T_RESTAURAR, T_SOBRE, T_TESTE };
Tela tela = T_INICIAL; int sel = 0; float selAnim = 0; uint32_t telaDesde = 0;
struct Nivel { Tela t; int s; };
Nivel pilha[10]; int npilha = 0;
int param = 0;                       // parâmetro da tela (qual backup, qual "em breve", etc.)
String editBuf; int editAlvo = 0, editCand = 0; uint8_t ipBuf[4]; int ipBloco = 0;
String aviso; uint32_t avisoAte = 0;  // mensagem curta no rodapé
bool ledsBateria = false;

void abrir(Tela t, int p = 0) { if (npilha < 10) pilha[npilha++] = {tela, sel}; tela = t; param = p; sel = 0; selAnim = 0; telaDesde = millis(); }
void trocar(Tela t) { tela = t; sel = 0; selAnim = 0; telaDesde = millis(); }
void voltar() { if (npilha) { npilha--; tela = pilha[npilha].t; sel = pilha[npilha].s; selAnim = sel; telaDesde = millis(); } else trocar(T_INICIAL); }
void avisar(const String &s, uint32_t ms = 1800) { aviso = s; avisoAte = millis() + ms; }

// lista genérica com ícones e barra de seleção deslizando
struct Item { const uint16_t *ic; String rotulo; String valor; };
void desenharLista(const Item *it, int n, int y0 = 15, int alt = 16) {
    int vis = (64 - y0) / alt;
    int topo = constrain((int)lroundf(selAnim) - 1, 0, max(0, n - vis));
    int ys = y0 + lroundf((selAnim - topo) * alt);
    oled.drawRBox(0, ys, 124, alt, 3);
    for (int k = 0; k < vis && topo + k < n; k++) {
        int y = y0 + k * alt, i = topo + k; bool on = (i == sel) && fabsf(selAnim - sel) < 0.5f;
        oled.setDrawColor(on ? 0 : 1);
        if (it[i].ic) icone(it[i].ic, 3, y + 2);
        txt(it[i].rotulo, it[i].ic ? 19 : 5, y + 12, B8);
        if (it[i].valor.length()) txt(it[i].valor, 120, y + 12, F6, 'r');
        oled.setDrawColor(1);
    }
    if (n > vis) { int bh = max(6, (64 - y0) * vis / n); oled.drawBox(126, y0 + (64 - y0 - bh) * topo / max(1, n - vis), 2, bh); }
}
// barra "segure": f = 0..1; o texto se inverte onde a barra passou
void barraSegure(int y, float f, const String &txtAntes, const String &txtFim) {
    oled.drawRFrame(2, y, 124, 14, 4);
    oled.setFontMode(1);
    txt(f < 1 ? txtAntes : txtFim, 64, y + 11, f < 1 ? F6 : B8, 'c');
    oled.setDrawColor(2); oled.drawBox(4, y + 2, lroundf(120 * constrain(f, 0.0f, 1.0f)), 10); oled.setDrawColor(1);
    oled.setFontMode(0);
}
void semBateriaMsg() { txt("Sem bateria", 64, 38, B12, 'c'); txt("encaixe para ver", 64, 54, F5, 'c'); }

// ---------------- barra de status ----------------
void barraStatus() {
    if (cfg.wifi) {
        static const uint8_t w[7] = {0x3E, 0x41, 0x1C, 0x22, 0x08, 0x08, 0x00};
        for (int j = 0; j < 7; j++) for (int i = 0; i < 7; i++) if (w[j] & (0x40 >> i)) oled.drawPixel(1 + i, 1 + j);
        oled.drawFrame(11, 1, 3, 5); txt(String(WiFi.softAPgetStationNum()), 16, 8, F5);
    }
    txt("Makita OBI", 64, 8, F5, 'c');
    oled.drawFrame(110, 1, 15, 7); oled.drawBox(125, 3, 2, 3);
    if (lendoAgora && (millis() / 250) % 2) oled.drawBox(112, 3, 11, 3);
    oled.drawHLine(0, 10, 128);
}

// ---------------- tela inicial (versão F) ----------------
void telaInicial(const Estado &e, uint32_t t) {
    barraStatus();
    if (!e.presente) {
        int y = 13 + lroundf(10 * ease(((t % 1600) / 1600.0f) / 0.6f));
        icone(IC_BATERIA, 6, y, 3); oled.drawBox(4, 58, 40, 2);
        txt("Encaixe", 88, 31, B12, 'c'); txt("a bateria", 88, 46, B12, 'c');
        txt(cfg.wifi ? cfg.ssid : String("Wi-Fi desligado"), 88, 60, F5, 'c');
        return;
    }
    float p = ease((millis() - e.lidaEm < 100000 ? (t - telaDesde) : 2000) / 900.0f);
    int w = txt(String(e.b.packVoltage, 2), 1, 37, L22); txt("V", 3 + w, 37, B10);
    oled.drawRFrame(94, 15, 29, 14, 2); oled.drawBox(123, 19, 3, 6); oled.drawBox(96, 17, lroundf(25 * e.carga / 100.0f * p), 10);
    txt(String(e.carga) + "%", 109, 39, B8, 'c');
    if (e.b.locked || e.b.errorCode) {
        String s = e.b.locked ? "TRAVADA" : "ERRO"; if (e.b.errorCode) s += "  erro " + String(e.b.errorCode);
        oled.drawRBox(0, 41, 128, 10, 2); oled.setDrawColor(0); txt(s, 64, 49, F5, 'c'); oled.setDrawColor(1);
    } else txt(String(e.b.model) + "  " + e.b.chargeCount + " cargas  " + String(e.b.tempCell, 0) + "°C", 64, 49, F5, 'c');
    const char *ch[] = {"MENU", "GIRE", "LER"}; const int cx[] = {21, 64, 107};
    for (int i = 0; i < 3; i++) { oled.drawRBox(cx[i] - 20, 52, 40, 12, 3); oled.setDrawColor(0); txt(ch[i], cx[i], 62, B8, 'c'); oled.setDrawColor(1); }
}

// ---------------- telas da bateria ----------------
void telaCelulas(const Estado &e, uint32_t t) {
    cabecalho(IC_CELULAS, "CÉLULAS", e.presente ? "dif " + String(lroundf(e.b.cellDiff * 1000)) + "mV" : "");
    if (!e.presente) { semBateriaMsg(); return; }
    float p = ease((t - telaDesde) / 1000.0f), mn = 9;
    for (int i = 0; i < 5; i++) mn = min(mn, e.b.cellVoltage[i]);
    for (int i = 0; i < 5; i++) { int y = 16 + i * 10; float v = e.b.cellVoltage[i];
        if (v == mn) { oled.drawBox(0, y - 1, 14, 9); oled.setDrawColor(0); } txt("C" + String(i + 1), 1, y + 7, F5); oled.setDrawColor(1);
        oled.drawFrame(16, y, 76, 8); oled.drawBox(18, y + 2, lroundf(72 * constrain((v - 3.0f) / 1.2f, 0.0f, 1.0f) * p), 4);
        txt(String(v, 3), 127, y + 7, F5, 'r'); }
}
void telaTemps(const Estado &e, uint32_t t) {
    cabecalho(IC_TERMO, "TEMPERATURAS");
    if (!e.presente) { semBateriaMsg(); return; }
    oled.drawVLine(63, 16, 48); float p = ease((t - telaDesde) / 1000.0f);
    struct { const char *n; float v; int x; } q[2] = {{"CÉLULAS", e.b.tempCell, 0}, {"MOSFET", e.b.tempMosfet, 65}};
    for (auto &k : q) {
        txt(k.n, k.x + 31, 24, F5, 'c'); icone(IC_TERMO, k.x + 2, 29);
        txt(String(lroundf(k.v * p)) + "°", k.x + 38, 46, L16, 'c');
        oled.drawFrame(k.x + 2, 55, 40, 7); oled.drawBox(k.x + 4, 57, lroundf(36 * constrain(k.v / 60, 0.0f, 1.0f) * p), 3);
        txt("60°", k.x + 61, 63, F5, 'r');
    }
}
void telaSaude(const Estado &e, uint32_t t) {
    cabecalho(IC_CORACAO, "SAÚDE");
    if (!e.presente) { semBateriaMsg(); return; }
    float p = ease((t - telaDesde) / 1500.0f); int cx = 25, cy = 39, r = 23;
    circulo(cx, cy, r); circulo(cx, cy, r - 8);
    arco(cx, cy, r - 7, r - 1, -PI / 2, -PI / 2 + 2 * PI * e.saude / 100.0f * p);
    txt(String(lroundf(e.saude * p)), cx, cy + 6, B12, 'c');
    int dif = lroundf(e.b.cellDiff * 1000);
    String l[4][2] = {{"Cargas", String(e.b.chargeCount)}, {"Células", dif <= 20 ? String("ok") : String(dif) + "mV"},
                      {"Erros", String(e.b.errorCode)}, {"Temp.", e.b.tempCell > 50 ? String("alta") : String("ok")}};
    for (int i = 0; i < 4; i++) { txt(l[i][0], 56, 24 + i * 11, F6); txt(l[i][1], 126, 24 + i * 11, B8, 'r'); }
}
void telaDetalhes(const Estado &e) {
    cabecalho(IC_LISTA, "DETALHES");
    if (!e.presente) { semBateriaMsg(); return; }
    String fab = String(e.b.mfgDate).substring(8, 10) + "/" + String(e.b.mfgDate).substring(5, 7) + "/" + String(e.b.mfgDate).substring(0, 4);
    String l[5][2] = {{"Modelo", e.b.model}, {"Fabricação", fab}, {"Capacidade", String(e.b.capacity, 1) + " Ah"},
                      {"ROM ID", hexBytes(e.b.romId, 4) + " .."}, {"Erro / trava", String(e.b.errorCode) + " / " + (e.b.locked ? "sim" : "não")}};
    for (int i = 0; i < 5; i++) { txt(l[i][0], 0, 23 + i * 10, F5); txt(l[i][1], 127, 23 + i * 10, F5, 'r'); }
}

// ---------------- menu ----------------
struct Entrada { const uint16_t *ic; const char *nome; Tela destino; };
const Entrada MENU[] = {{IC_BATERIA, "Bateria", T_BATERIA}, {IC_RELOGIO, "Histórico", T_HIST}, {IC_CHAVE, "Ferramentas", T_FERR},
                        {IC_WIFI, "Wi-Fi", T_WIFI}, {IC_ENGREN, "Configurações", T_CONFIG}, {IC_INFO, "Sobre", T_SOBRE}};
constexpr int NMENU = 6;
void telaMenu() {
    if (cfg.estilo == 0) {
        cabecalho(IC_LISTA, "MENU", String(sel + 1) + "/" + NMENU);
        Item it[NMENU]; for (int i = 0; i < NMENU; i++) it[i] = {MENU[i].ic, MENU[i].nome, ">"};
        desenharLista(it, NMENU);
        return;
    }
    int k = lroundf(selAnim); float off = (selAnim - k) * -40;
    for (int d = -2; d <= 2; d++) { int i = k + d; if (i < 0 || i >= NMENU) continue; int x = 52 + d * 40 + lroundf(off);
        if (d == 0) { oled.drawRFrame(x - 6, 2, 36, 34, 6); icone(MENU[i].ic, x, 7, 2); } else icone(MENU[i].ic, x + 6, 14); }
    txt(MENU[sel].nome, 64, 51, B10, 'c');
    for (int i = 0; i < NMENU; i++) { if (i == sel) oled.drawBox(46 + i * 7, 58, 5, 5); else oled.drawFrame(47 + i * 7, 59, 3, 3); }
}

// ---------------- listas dos submenus ----------------
const Item ITENS_BATERIA[] = {{IC_CELULAS, "Células", ">"}, {IC_TERMO, "Temperaturas", ">"}, {IC_CORACAO, "Saúde", ">"}, {IC_LISTA, "Detalhes", ">"}};
const Tela DEST_BATERIA[] = {T_CELULAS, T_TEMPS, T_SAUDE, T_DETALHES};
const Item ITENS_FERR[] = {{IC_DISCO, "Backup", ">"}, {IC_CADEADO, "Destravar", "!"}, {IC_VASSOURA, "Zerar contad.", "!"}, {IC_LAMPADA, "LEDs bateria", ">"}};

int nItensWifi() { return 5; }
void itensWifi(Item *it) {
    it[0] = {IC_WIFI, "Status e QR", ">"}; it[1] = {IC_WIFI, "Wi-Fi", cfg.wifi ? "ligado" : "deslig."};
    it[2] = {IC_LISTA, "Nome", ">"}; it[3] = {IC_CADEADO, "Senha", ">"}; it[4] = {IC_ENGREN, "Endereço IP", ">"};
}
constexpr int NCONFIG = 7;
void itensConfig(Item *it) {
    it[0] = {IC_LAMPADA, "Brilho", TXT_BRILHO[cfg.brilho]}; it[1] = {IC_ALERTA, "Bipe", TXT_BIPE[cfg.bipe]};
    it[2] = {IC_LAMPADA, "LED", cfg.led ? "ligado" : "deslig."}; it[3] = {IC_CELULAS, "Leitura", TXT_LEITURA[cfg.leitura]};
    it[4] = {IC_RELOGIO, "Apagar tela", TXT_APAGAR[cfg.apagar]}; it[5] = {IC_LISTA, "Estilo menu", TXT_ESTILO[cfg.estilo]};
    it[6] = {IC_INFO, "Restaurar", ""};
}

// ---------------- QR code do Wi-Fi ----------------
uint8_t qr[41][6]; int qrTam = 0; String qrTexto;
void qrGuardar(esp_qrcode_handle_t h) {
    qrTam = esp_qrcode_get_size(h); if (qrTam > 41) { qrTam = 0; return; }
    memset(qr, 0, sizeof(qr));
    for (int y = 0; y < qrTam; y++) for (int x = 0; x < qrTam; x++) if (esp_qrcode_get_module(h, x, y)) qr[y][x / 8] |= 1 << (x % 8);
}
void qrAtualizar() {
    String s = "WIFI:T:WPA;S:" + cfg.ssid + ";P:" + cfg.senha + ";;";
    if (s == qrTexto) return; qrTexto = s;
    esp_qrcode_config_t c = ESP_QRCODE_CONFIG_DEFAULT(); c.display_func = qrGuardar; c.max_qrcode_version = 6; c.qrcode_ecc_level = ESP_QRCODE_ECC_LOW;
    if (esp_qrcode_generate(&c, s.c_str()) != ESP_OK) qrTam = 0;
}
void telaWifiStatus() {
    cabecalho(IC_WIFI, "WI-FI", cfg.wifi ? "ligado" : "desligado");
    txt("Rede", 0, 23, F5); txt(cfg.ssid, 0, 33, F6); txt("IP", 0, 44, F5); txt(ipTexto(), 0, 54, B8);
    txt(String(WiFi.softAPgetStationNum()) + " conectado(s)", 0, 63, F5);
    qrAtualizar();
    if (qrTam && qrTam <= 45) {
        int e = qrTam <= 23 ? 2 : 1, tam = qrTam * e + 4, x0 = 128 - tam, y0 = 15 + max(0, (49 - tam) / 2);
        oled.drawBox(x0, y0, tam, tam); oled.setDrawColor(0);
        for (int y = 0; y < qrTam; y++) for (int x = 0; x < qrTam; x++) if (qr[y][x / 8] & (1 << (x % 8))) oled.drawBox(x0 + 2 + x * e, y0 + 2 + y * e, e, e);
        oled.setDrawColor(1);
    } else txt("QR no site", 127, 40, F5, 'r');
}

// ---------------- edição de texto e IP ----------------
const char CARS[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.@#!";
constexpr int NCARS = sizeof(CARS) - 1;
void telaEditaTxt(uint32_t t) {
    cabecalho(editAlvo ? IC_CADEADO : IC_LISTA, editAlvo ? "SENHA" : "NOME DA REDE", String(editBuf.length()) + "/" + (editAlvo ? 63 : 32));
    String vis = editBuf; while (larg(vis, B10) > 118) vis = vis.substring(1);
    int w = txt(vis, 2, 30, B10); if ((t / 400) % 2) oled.drawBox(4 + w, 20, 2, 12);
    oled.drawHLine(0, 34, 128);
    for (int d = -4; d <= 4; d++) { char c[2] = {CARS[(editCand + d + NCARS) % NCARS], 0}; txt(c, 64 + d * 14, 51, d == 0 ? B12 : F6, 'c'); }
    oled.drawRFrame(55, 38, 18, 17, 3);
    txt("BACK apaga  CONF salva", 64, 63, F5, 'c');
}
void telaEditaIp(uint32_t t) {
    cabecalho(IC_WIFI, "ENDEREÇO IP");
    String partes[4]; int total = 0; for (int i = 0; i < 4; i++) { partes[i] = String(ipBuf[i]); total += larg(partes[i], B14); }
    total += 3 * larg(".", B14) + 6; int x = 64 - total / 2;
    for (int i = 0; i < 4; i++) { int w = larg(partes[i], B14);
        if (i == ipBloco) { x += 3; oled.drawRBox(x - 3, 27, w + 6, 19, 3); oled.setDrawColor(0); }
        txt(partes[i], x, 43, B14); oled.setDrawColor(1);
        if (i == ipBloco) { int b = (t / 300) % 2, m = x + w / 2; oled.drawTriangle(m - 4, 24 - b, m + 4, 24 - b, m, 19 - b); oled.drawTriangle(m - 4, 49 + b, m + 4, 49 + b, m, 54 + b); x += 3; }
        x += w; if (i < 3) x += txt(".", x, 43, B14); }
    txt("gire muda  aperte avança", 64, 63, F5, 'c');
}

// ---------------- demais telas ----------------
void telaHist() {
    cabecalho(IC_RELOGIO, "HISTÓRICO", String(hist.n) + "/" + HIST_MAX);
    int n = hist.n + 1; Item *it = new Item[n];
    for (int i = 0; i < hist.n; i++) it[i] = {IC_BATERIA, String(hist.it[i].modelo) + "  " + dataCurta(hist.it[i].quando), String(hist.it[i].saude) + "%"};
    it[hist.n] = {IC_ALERTA, "Apagar tudo", ""};
    desenharLista(it, n); delete[] it;
}
void telaBackup() {
    cabecalho(IC_DISCO, "BACKUP", String(bkps.n) + "/" + BKP_MAX);
    int n = bkps.n + 1; Item *it = new Item[n];
    it[0] = {IC_DISCO, "Salvar agora", ">"};
    for (int i = 0; i < bkps.n; i++) it[i + 1] = {nullptr, "#" + String(bkps.b[i].numero) + " " + bkps.b[i].modelo + " " + dataCurta(bkps.b[i].quando), String(bkps.b[i].cargas) + "c"};
    desenharLista(it, n); delete[] it;
}
void telaBkpVer(uint32_t t) {
    if (param < 0 || param >= bkps.n) { voltar(); return; }
    const Backup &k = bkps.b[param];
    cabecalho(IC_DISCO, "BACKUP", "#" + String(k.numero));
    int n = min(32, (int)((t - telaDesde) / 40));
    for (int i = 0; i < n; i++) { char h[3]; snprintf(h, 3, "%02X", k.dados[8 + i]); txt(h, (i % 8) * 16, 23 + (i / 8) * 9, F5); }
    if (n >= 32) { oled.drawBox(0, 54, 128, 10); oled.setDrawColor(0); txt(String(k.cargas) + " cargas  ·  40 bytes", 64, 62, F5, 'c'); oled.setDrawColor(1); }
}
void telaEmBreve() {
    bool zerar = param == 1;
    cabecalho(zerar ? IC_VASSOURA : IC_CADEADO, zerar ? "ZERAR" : "DESTRAVAR");
    icone(zerar ? IC_VASSOURA : IC_CADEADO, 4, 20, 2);
    txt("Em breve", 34, 30, B12);
    txt("Vai gravar na", 34, 41, F5); txt("bateria: só com", 34, 50, F5); txt("backup e teste.", 34, 59, F5);
}
void telaLeds() {
    cabecalho(IC_LAMPADA, "LEDS DA BATERIA");
    icone(IC_LAMPADA, 4, 22, 2);
    txt(ledsBateria ? "Acesos" : "Apagados", 34, 33, B12);
    txt("Aperte p/ trocar", 34, 46, F5); txt("Só os LEDs dela", 34, 56, F5);
}
void telaSobre() {
    cabecalho(IC_INFO, "SOBRE");
    uint32_t s = millis() / 1000; char up[12]; snprintf(up, sizeof(up), "%02lu:%02lu:%02lu", s / 3600, (s / 60) % 60, s % 60);
    Estado e = copiaEstado();
    Item it[5] = {{nullptr, "Versão", MAKITA_OBI_VERSAO}, {nullptr, "Memória livre", String(ESP.getFreeHeap() / 1024) + " KB"},
                  {nullptr, "Ligado há", up}, {nullptr, "Leituras", String(e.leituras)}, {IC_CHECK, "Teste", ">"}};
    desenharLista(it, 5);
}
void telaTeste() {
    cabecalho(IC_CHECK, "TESTE", "segure BACK: sai");
    txt("PSH", 4, 28, F6); txt(digitalRead(PIN_PSH) ? "-" : "ON", 40, 28, B8);
    txt("BACK", 4, 40, F6); txt(digitalRead(PIN_BAK) ? "-" : "ON", 40, 40, B8);
    txt("CONF", 4, 52, F6); txt(digitalRead(PIN_CON) ? "-" : "ON", 40, 52, B8);
    txt("Giro", 70, 28, F6); txt(String(giroBruto / 4), 124, 28, B8, 'r');
    int m = (millis() / 600) % 3; led(m == 0, m == 1);
    txt(m == 0 ? "LED verde" : m == 1 ? "LED verm." : "LED off", 124, 44, F5, 'r');
}
void telaSegurar(const uint16_t *ic, const String &tit, const String &l1, const String &l2, Botao &b, uint32_t ms, const String &txtB) {
    cabecalho(ic, tit); txt(l1, 64, 30, B10, 'c'); txt(l2, 64, 42, F5, 'c');
    float f = b.baixo ? (millis() - b.desde) / (float)ms : 0;
    barraSegure(48, f, txtB, "OK!");
}

// ---------------- partida ----------------
float partidaAntes = 0;
void partida(float alvo, const char *etapa) {
    uint32_t t0 = millis();
    while (millis() - t0 < 450) {
        float f = partidaAntes + (alvo - partidaAntes) * ease((millis() - t0) / 450.0f);
        oled.clearBuffer();
        icone(IC_BATERIA, 2, 2, 2); txt("MAKITA OBI", 78, 14, B8, 'c'); txt(String("18V LXT  ·  v") + MAKITA_OBI_VERSAO, 78, 25, F5, 'c');
        oled.drawRFrame(10, 33, 102, 16, 4); oled.drawBox(112, 37, 4, 8);
        for (int i = 0; i < 10; i++) if (i < (int)(f * 10)) oled.drawBox(13 + i * 10, 36, 8, 10);
        txt(etapa, 64, 62, F6, 'c');
        oled.sendBuffer(); delay(16);
    }
    partidaAntes = alvo;
}

// ---------------- inicialização ----------------
void iniciar() {
    pinMode(PIN_PSH, INPUT_PULLUP); pinMode(PIN_BAK, INPUT_PULLUP); pinMode(PIN_CON, INPUT_PULLUP);
    pinMode(PIN_TRA, INPUT_PULLUP); pinMode(PIN_TRB, INPUT_PULLUP);
    pinMode(PIN_LED_VERDE, OUTPUT); pinMode(PIN_LED_VERM, OUTPUT); pinMode(PIN_BUZ, OUTPUT);
    giroUlt = (digitalRead(PIN_TRA) << 1) | digitalRead(PIN_TRB);
    attachInterrupt(PIN_TRA, isrGiro, CHANGE); attachInterrupt(PIN_TRB, isrGiro, CHANGE);
    Wire.begin(PIN_SDA, PIN_SCL); Wire.setClock(400000);
    oled.begin(); aplicarBrilho();
    led(false, false);
    ultimaAcao = millis();
}

// ---------------- eventos ----------------
// Lê botões: devolve evento curto; "longo" fica com o tempo apertado (para as barras de segurar)
Ev lerBotao(Botao &b, Ev curto) {
    bool baixo = !digitalRead(b.pin); uint32_t agora = millis();
    if (baixo && !b.baixo) { b.baixo = true; b.desde = agora; b.longoUsado = false; ultimaAcao = agora; }
    else if (!baixo && b.baixo) { b.baixo = false; if (agora - b.desde > 30 && !b.longoUsado && agora - b.desde < 700) return curto; }
    return NADA;
}
bool segurou(Botao &b, uint32_t ms) { if (b.baixo && !b.longoUsado && millis() - b.desde >= ms) { b.longoUsado = true; return true; } return false; }

void girar(int d, int n) { sel = constrain(sel + d, 0, n - 1); }

void tratar(Ev ev) {
    Estado e = copiaEstado();
    int d = ev == GIRO_MAIS ? 1 : ev == GIRO_MENOS ? -1 : 0;
    switch (tela) {
        case T_INICIAL:
            if (d) abrir(T_CELULAS);
            else if (ev == APERTA) abrir(T_MENU);
            else if (ev == CONFIRMA) { pedirLeitura(); clique(); avisar("Lendo..."); }
            break;
        case T_CELULAS: case T_TEMPS: case T_SAUDE: case T_DETALHES: {
            static const Tela ciclo[] = {T_CELULAS, T_TEMPS, T_SAUDE, T_DETALHES};
            if (d) { int i = 0; while (ciclo[i] != tela) i++; trocar(ciclo[(i + d + 4) % 4]); }
            else if (ev == VOLTA || ev == APERTA) voltar();
            else if (ev == CONFIRMA) { pedirLeitura(); clique(); }
            break; }
        case T_MENU:
            if (d) girar(d, NMENU); else if (ev == APERTA) abrir(MENU[sel].destino); else if (ev == VOLTA) voltar();
            break;
        case T_BATERIA:
            if (d) girar(d, 4); else if (ev == APERTA) abrir(DEST_BATERIA[sel]); else if (ev == VOLTA) voltar();
            break;
        case T_HIST:
            if (d) girar(d, hist.n + 1); else if (ev == VOLTA) voltar();
            else if (ev == APERTA && sel == hist.n) abrir(T_HIST_APAGAR);
            break;
        case T_HIST_APAGAR: case T_RESTAURAR:
            if (ev == VOLTA) voltar();
            break;
        case T_FERR:
            if (d) girar(d, 4); else if (ev == VOLTA) voltar();
            else if (ev == APERTA) { if (sel == 0) abrir(T_BACKUP); else if (sel == 3) abrir(T_LEDS); else abrir(T_EMBREVE, sel == 2); }
            break;
        case T_BACKUP:
            if (d) girar(d, bkps.n + 1); else if (ev == VOLTA) voltar();
            else if (ev == APERTA) {
                if (sel == 0) { if (criarBackup()) { alertaOk(); abrir(T_BKP_VER, 0); } else { alertaRuim(); avisar("Sem bateria"); } }
                else abrir(T_BKP_VER, sel - 1);
            }
            break;
        case T_BKP_VER: case T_EMBREVE: case T_WIFI_STATUS: if (ev == VOLTA || ev == APERTA) voltar(); break;
        case T_LEDS:
            if (ev == VOLTA) voltar();
            else if (ev == APERTA) { if (!e.presente) { alertaRuim(); avisar("Sem bateria"); } else { ledsBateria = !ledsBateria; comandoLedsBateria(ledsBateria); clique(); } }
            break;
        case T_WIFI:
            if (d) girar(d, nItensWifi()); else if (ev == VOLTA) voltar();
            else if (ev == APERTA) switch (sel) {
                case 0: abrir(T_WIFI_STATUS); break;
                case 1: cfg.wifi = !cfg.wifi; salvarConfig(); agendarReinicioWifi(); clique(); break;
                case 2: case 3: editAlvo = sel - 2; editBuf = editAlvo ? cfg.senha : cfg.ssid; editCand = 0; abrir(T_EDITA_TXT); break;
                case 4: memcpy(ipBuf, cfg.ip, 4); ipBloco = 2; abrir(T_EDITA_IP); break;
            }
            break;
        case T_EDITA_TXT:
            if (d) editCand = (editCand + d + NCARS) % NCARS;
            else if (ev == APERTA) { if (editBuf.length() < (editAlvo ? 63u : 32u)) { editBuf += CARS[editCand]; clique(); } }
            else if (ev == VOLTA) { if (editBuf.length()) editBuf.remove(editBuf.length() - 1); else voltar(); }
            break;
        case T_EDITA_IP:
            if (d) { int lim = ipBloco == 3 ? 254 : 255, mn = ipBloco == 3 || ipBloco == 0 ? 1 : 0; int v = ipBuf[ipBloco] + d; if (v > lim) v = mn; if (v < mn) v = lim; ipBuf[ipBloco] = v; }
            else if (ev == APERTA) ipBloco = (ipBloco + 1) % 4;
            else if (ev == VOLTA) voltar();
            break;
        case T_CONFIG:
            if (d) girar(d, NCONFIG); else if (ev == VOLTA) voltar();
            else if (ev == APERTA) {
                switch (sel) {
                    case 0: cfg.brilho = (cfg.brilho + 1) % 4; aplicarBrilho(); break;
                    case 1: cfg.bipe = (cfg.bipe + 1) % 3; break;
                    case 2: cfg.led = !cfg.led; break;
                    case 3: cfg.leitura = (cfg.leitura + 1) % 4; pedirLeitura(); break;
                    case 4: cfg.apagar = (cfg.apagar + 1) % 4; break;
                    case 5: cfg.estilo = (cfg.estilo + 1) % 2; break;
                    case 6: abrir(T_RESTAURAR); return;
                }
                salvarConfig(); clique();
            }
            break;
        case T_SOBRE:
            if (d) girar(d, 5); else if (ev == VOLTA) voltar(); else if (ev == APERTA && sel == 4) abrir(T_TESTE);
            break;
        case T_TESTE: if (ev != NADA && ev != VOLTA) bipe(ev == APERTA ? 1500 : ev == CONFIRMA ? 2500 : 2000, 40); break;
    }
}

// Ações de "segurar" (rodam todo quadro)
void tratarSegurar() {
    if (tela == T_HIST_APAGAR && segurou(bCon, 2000)) { apagarHist(); logf("Histórico apagado"); alertaOk(); voltar(); sel = 0; }
    if (tela == T_RESTAURAR) {
        if (segurou(bBak, 10000)) { restaurarPadrao(); salvarConfig(); aplicarBrilho(); agendarReinicioWifi(); logf("Configurações restauradas"); alertaOk(); npilha = 0; trocar(T_INICIAL); avisar("Padrão restaurado"); }
        else if (!bBak.baixo && millis() - telaDesde > 300 && bBak.desde > telaDesde) voltar();
    }
    if (tela == T_EDITA_TXT) {
        if (segurou(bCon, 1200)) {
            bool ok = editAlvo ? editBuf.length() >= 8 : editBuf.length() >= 1;
            if (!ok) { alertaRuim(); avisar(editAlvo ? "Mínimo 8 caracteres" : "Nome vazio"); }
            else { (editAlvo ? cfg.senha : cfg.ssid) = editBuf; salvarConfig(); agendarReinicioWifi(); logf("Wi-Fi: %s alterado", editAlvo ? "senha" : "nome"); alertaOk(); voltar(); avisar("Salvo! Wi-Fi reinicia"); }
        }
        if (segurou(bBak, 1200)) voltar();
    }
    if (tela == T_EDITA_IP && segurou(bCon, 1200)) {
        memcpy(cfg.ip, ipBuf, 4); salvarConfig(); agendarReinicioWifi(); logf("Wi-Fi: IP %s", ipTexto().c_str()); alertaOk(); voltar(); avisar("Novo IP: " + ipTexto());
    }
    if (tela == T_TESTE && segurou(bBak, 1000)) { led(false, false); voltar(); }
}

// ---------------- laço principal da tela ----------------
uint32_t ultimoQuadro = 0;
void atualizar() {
    uint32_t agora = millis();
    // eventos da leitura
    if (eventoNovaBateria) { eventoNovaBateria = false; Estado e = copiaEstado(); ultimaAcao = agora;
        if (e.b.locked || e.b.errorCode) alertaRuim(); else alertaOk();
        if (tela == T_INICIAL) telaDesde = agora; }
    if (eventoSaiuBateria) { eventoSaiuBateria = false; ultimaAcao = agora; }

    // entradas
    static int giroBase = 0;
    int g; noInterrupts(); g = giroBruto; interrupts();
    Ev evs[4]; int nev = 0;
    while (g - giroBase >= 4) { giroBase += 4; evs[nev < 4 ? nev++ : 3] = GIRO_MAIS; }
    while (giroBase - g >= 4) { giroBase -= 4; evs[nev < 4 ? nev++ : 3] = GIRO_MENOS; }
    if (nev) ultimaAcao = agora;
    Ev b1 = lerBotao(bPsh, APERTA), b2 = lerBotao(bBak, VOLTA), b3 = lerBotao(bCon, CONFIRMA);
    if (b1) evs[nev < 4 ? nev++ : 3] = b1; if (b2) evs[nev < 4 ? nev++ : 3] = b2; if (b3) evs[nev < 4 ? nev++ : 3] = b3;
    while (filaIni != filaFim && nev < 4) { evs[nev++] = filaRemota[filaIni]; filaIni = (filaIni + 1) % 8; ultimaAcao = agora; }

    // tela apagada: qualquer ação só acorda
    uint32_t lim = MS_APAGAR[cfg.apagar];
    if (dormindo) { if (agora - ultimaAcao < 200) { dormindo = false; oled.setPowerSave(0); } else return; nev = 0; }
    else if (lim && agora - ultimaAcao > lim && tela != T_TESTE) { dormindo = true; oled.setPowerSave(1); led(false, false); return; }

    for (int i = 0; i < nev; i++) tratar(evs[i]);
    tratarSegurar();

    if (agora - ultimoQuadro < 25) return;   // ~40 quadros/s
    ultimoQuadro = agora;
    selAnim += (sel - selAnim) * 0.35f; if (fabsf(sel - selAnim) < 0.02f) selAnim = sel;

    Estado e = copiaEstado();
    if (tela != T_TESTE) { bool ruim = e.b.locked || e.b.errorCode; led(cfg.led && e.presente && !ruim, cfg.led && e.presente && ruim); }

    oled.clearBuffer();
    switch (tela) {
        case T_INICIAL: telaInicial(e, agora); break;
        case T_MENU: telaMenu(); break;
        case T_BATERIA: cabecalho(IC_BATERIA, "BATERIA"); desenharLista(ITENS_BATERIA, 4); break;
        case T_CELULAS: telaCelulas(e, agora); break;
        case T_TEMPS: telaTemps(e, agora); break;
        case T_SAUDE: telaSaude(e, agora); break;
        case T_DETALHES: telaDetalhes(e); break;
        case T_HIST: telaHist(); break;
        case T_HIST_APAGAR: telaSegurar(IC_ALERTA, "APAGAR HISTÓRICO", String(hist.n) + " leituras", "BACK cancela", bCon, 2000, "Segure CONFIRM"); break;
        case T_FERR: cabecalho(IC_CHAVE, "FERRAMENTAS"); desenharLista(ITENS_FERR, 4); break;
        case T_BACKUP: telaBackup(); break;
        case T_BKP_VER: telaBkpVer(agora); break;
        case T_EMBREVE: telaEmBreve(); break;
        case T_LEDS: telaLeds(); break;
        case T_WIFI: { cabecalho(IC_WIFI, "WI-FI"); Item it[5]; itensWifi(it); desenharLista(it, 5); break; }
        case T_WIFI_STATUS: telaWifiStatus(); break;
        case T_EDITA_TXT: telaEditaTxt(agora); break;
        case T_EDITA_IP: telaEditaIp(agora); break;
        case T_CONFIG: { cabecalho(IC_ENGREN, "CONFIGURAÇÕES"); Item it[NCONFIG]; itensConfig(it); desenharLista(it, NCONFIG); break; }
        case T_RESTAURAR: telaSegurar(IC_INFO, "RESTAURAR PADRÃO", "Wi-Fi e ajustes", "voltam ao original", bBak, 10000, "Segure BACK 10 s"); break;
        case T_SOBRE: telaSobre(); break;
        case T_TESTE: telaTeste(); break;
    }
    if (agora < avisoAte) { int w = larg(aviso, F5) + 8; oled.setDrawColor(0); oled.drawBox(64 - w / 2 - 1, 51, w + 2, 13); oled.setDrawColor(1);
        oled.drawRBox(64 - w / 2, 52, w, 12, 3); oled.setDrawColor(0); txt(aviso, 64, 61, F5, 'c'); oled.setDrawColor(1); }
    oled.sendBuffer();
}

}  // namespace ui

// Tela OLED, botões, giratório, LED e buzzer do leitor Makita.
// Pinos conforme PLANO-DO-APARELHO.md (mesmos do teste-hardware).
#pragma once
#include <Wire.h>
#include <U8g2lib.h>

namespace tela {

constexpr int PIN_SDA = 5, PIN_SCL = 6;
constexpr int PIN_PSH = 8, PIN_BAK = 2, PIN_CON = 9, PIN_TRA = 20, PIN_TRB = 21;
constexpr int PIN_LED_VERM = 10, PIN_LED_VERDE = 7;  // conferido na bancada: GPIO7 acende verde
constexpr int PIN_BUZ = 0;
constexpr int PAGINAS = 3;
constexpr uint32_t INTERVALO_MS = 3000;  // leitura automática

U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

volatile int giro = 0;
volatile uint8_t ultimo = 0;
int pagina = 0;
bool temBateria = false;
uint32_t ultimaLeitura = 0;
bool conAntes = false;

void IRAM_ATTR isrGiro() {
    uint8_t e = (digitalRead(PIN_TRA) << 1) | digitalRead(PIN_TRB);
    static const int8_t t[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
    giro += t[(ultimo << 2) | e];
    ultimo = e;
}

void led(bool verm, bool verde) {
    digitalWrite(PIN_LED_VERM, verm);
    digitalWrite(PIN_LED_VERDE, verde);
}

void bipe(int f, int ms) { tone(PIN_BUZ, f, ms); }

void mensagem(const char *l1, const char *l2 = "") {
    oled.clearBuffer();
    oled.setFont(u8g2_font_7x14B_tf);
    oled.drawStr(0, 14, "Leitor Makita");
    oled.drawHLine(0, 17, 128);
    oled.setFont(u8g2_font_6x12_tf);
    oled.drawStr(0, 36, l1);
    oled.drawStr(0, 52, l2);
    oled.sendBuffer();
}

void iniciar() {
    pinMode(PIN_PSH, INPUT_PULLUP);
    pinMode(PIN_BAK, INPUT_PULLUP);
    pinMode(PIN_CON, INPUT_PULLUP);
    pinMode(PIN_TRA, INPUT_PULLUP);
    pinMode(PIN_TRB, INPUT_PULLUP);
    pinMode(PIN_LED_VERM, OUTPUT);
    pinMode(PIN_LED_VERDE, OUTPUT);
    pinMode(PIN_BUZ, OUTPUT);
    ultimo = (digitalRead(PIN_TRA) << 1) | digitalRead(PIN_TRB);
    attachInterrupt(PIN_TRA, isrGiro, CHANGE);
    attachInterrupt(PIN_TRB, isrGiro, CHANGE);
    Wire.begin(PIN_SDA, PIN_SCL);
    oled.begin();
    led(false, false);
    mensagem("Iniciando...");
}

void desenhar() {
    const BatteryData &b = batteryData;
    char s[32];
    oled.clearBuffer();
    if (!temBateria) {
        mensagem("Encaixe a bateria", "Wi-Fi: OpenBatteryInfo");
        return;
    }
    // Cabeçalho: modelo + status + página
    oled.setFont(u8g2_font_7x14B_tf);
    oled.drawStr(0, 13, b.model);
    oled.setFont(u8g2_font_6x12_tf);
    const char *st = b.locked ? "TRAVADA" : (b.errorCode ? "ERRO" : "OK");
    oled.drawStr(128 - oled.getStrWidth(st) - 14, 12, st);
    snprintf(s, sizeof(s), "%d", pagina + 1);
    oled.drawStr(122, 12, s);
    oled.drawHLine(0, 16, 128);

    if (pagina == 0) {
        oled.setFont(u8g2_font_logisoso16_tf);
        snprintf(s, sizeof(s), "%.2fV", b.packVoltage);
        oled.drawStr(0, 38, s);
        oled.setFont(u8g2_font_6x12_tf);
        snprintf(s, sizeof(s), "Cargas: %u", b.chargeCount);
        oled.drawStr(0, 52, s);
        snprintf(s, sizeof(s), "Dif: %dmV  %.0fC", (int)(b.cellDiff * 1000 + 0.5f), b.tempCell);
        oled.drawStr(0, 64, s);
    } else if (pagina == 1) {
        for (int i = 0; i < 5; i++) {
            snprintf(s, sizeof(s), "C%d %.3f", i + 1, b.cellVoltage[i]);
            oled.drawStr(i < 3 ? 0 : 66, 29 + (i % 3) * 12, s);
        }
        snprintf(s, sizeof(s), "Dif %dmV", (int)(b.cellDiff * 1000 + 0.5f));
        oled.drawStr(66, 53, s);
    } else {
        snprintf(s, sizeof(s), "Fabric.: %s", b.mfgDate);
        oled.drawStr(0, 29, s);
        snprintf(s, sizeof(s), "Temp cel: %.1fC", b.tempCell);
        oled.drawStr(0, 41, s);
        snprintf(s, sizeof(s), "Temp FET: %.1fC", b.tempMosfet);
        oled.drawStr(0, 53, s);
        snprintf(s, sizeof(s), "Erro: %u  Trava: %s", b.errorCode, b.locked ? "sim" : "nao");
        oled.drawStr(0, 64, s);
    }
    oled.sendBuffer();
}

void lerBateria(bool manual) {
    bool antes = temBateria;
    bool ok = readBatteryInfo();
    if (ok) {
        readBatteryModel();
        readBatteryVoltages();
    }
    temBateria = ok;
    if (ok) {
        led(batteryData.locked || batteryData.errorCode, !(batteryData.locked || batteryData.errorCode));
        if (!antes || manual) {
            if (batteryData.locked || batteryData.errorCode) { bipe(800, 150); delay(200); bipe(800, 150); }
            else bipe(2500, 80);
        }
    } else {
        led(false, false);
        if (manual) bipe(400, 200);
    }
    ultimaLeitura = millis();
    desenhar();
}

// Chamar no loop()
void atualizar() {
    // Giratório troca de página
    int g;
    noInterrupts(); g = giro; interrupts();
    if (g >= 4 || g <= -4) {
        noInterrupts(); giro = 0; interrupts();
        pagina = (pagina + (g > 0 ? 1 : PAGINAS - 1)) % PAGINAS;
        desenhar();
    }
    // CONFIRM ou apertar o giratório: lê de novo na hora
    bool con = !digitalRead(PIN_CON) || !digitalRead(PIN_PSH);
    if (con && !conAntes) lerBateria(true);
    conAntes = con;
    // Leitura automática
    if (millis() - ultimaLeitura > INTERVALO_MS) lerBateria(false);
}

}  // namespace tela

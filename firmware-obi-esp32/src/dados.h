// Dados da bateria compartilhados entre a leitura (tarefa própria), a tela e o site.
#pragma once
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

#define MAKITA_OBI_VERSAO "0.2.0"

struct BatteryData {
    bool valid;
    char model[16];
    bool locked;
    uint16_t chargeCount;
    char mfgDate[16];       // AAAA-MM-DD
    float capacity;         // Ah
    uint8_t errorCode;
    uint8_t romId[8];
    uint8_t raw[32];        // mensagem da leitura 0xAA 0x00 (sem a ROM ID)
    float packVoltage;
    float cellVoltage[5];
    float cellDiff;
    float tempCell;
    float tempMosfet;
};

// Estado visto pela tela e pelo site (cópia protegida por mutex)
struct Estado {
    bool presente = false;      // bateria respondeu na última leitura
    BatteryData b{};
    uint8_t carga = 0;          // % estimada pela tensão média das células
    uint8_t saude = 0;          // nota 0..100 (estimativa nossa)
    uint32_t lidaEm = 0;        // millis() da última leitura boa
    uint32_t leituras = 0;      // leituras boas desde que ligou
    uint32_t falhas = 0;
};

extern Estado estado;
extern SemaphoreHandle_t mtxEstado;
extern volatile bool lendoAgora;

inline Estado copiaEstado() {
    Estado e;
    xSemaphoreTake(mtxEstado, portMAX_DELAY);
    e = estado;
    xSemaphoreGive(mtxEstado);
    return e;
}

// Carga estimada pela tensão de repouso de uma célula de Li-ion
inline uint8_t cargaPorTensao(float v) {
    static const float V[] = {3.00f, 3.30f, 3.50f, 3.60f, 3.70f, 3.80f, 3.90f, 4.00f, 4.10f, 4.20f};
    static const float P[] = {0, 5, 10, 20, 35, 50, 65, 80, 92, 100};
    if (v <= V[0]) return 0;
    if (v >= V[9]) return 100;
    for (int i = 1; i < 10; i++)
        if (v < V[i]) return (uint8_t)(P[i - 1] + (P[i] - P[i - 1]) * (v - V[i - 1]) / (V[i] - V[i - 1]) + 0.5f);
    return 100;
}

// Nota de saúde (0..100): cargas, desequilíbrio, erro, trava e temperatura
inline uint8_t calcularSaude(const BatteryData &b) {
    float n = 100;
    n -= min(40.0f, b.chargeCount / 10.0f);
    float difMv = b.cellDiff * 1000;
    if (difMv > 20) n -= min(30.0f, (difMv - 20) / 2);
    if (b.errorCode) n -= 30;
    if (b.locked) n -= 20;
    if (b.tempCell > 50) n -= 10;
    return (uint8_t)constrain((int)(n + 0.5f), 0, 100);
}

inline String hexBytes(const uint8_t *p, int n, const char *sep = " ") {
    String s; char h[4];
    for (int i = 0; i < n; i++) { snprintf(h, sizeof(h), "%02X", p[i]); if (i) s += sep; s += h; }
    return s;
}

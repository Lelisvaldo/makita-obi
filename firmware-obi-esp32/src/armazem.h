// Histórico de baterias lidas, backups da memória e registro (debug).
#pragma once
#include <Arduino.h>
#include <Preferences.h>
#include <sys/time.h>
#include "dados.h"

// ---------------- registro (debug) ----------------
constexpr int LOG_LINHAS = 60;
struct Registro { uint32_t seq = 0; String linhas[LOG_LINHAS]; };
extern Registro reg;
extern SemaphoreHandle_t mtxLog;

inline bool horaValida() { return time(nullptr) > 1700000000; }

inline String horaTexto() {
    char b[16];
    if (horaValida()) { time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm); strftime(b, sizeof(b), "%H:%M:%S", &tm); }
    else { uint32_t s = millis() / 1000; snprintf(b, sizeof(b), "+%02lu:%02lu:%02lu", s / 3600, (s / 60) % 60, s % 60); }
    return b;
}

inline void logf(const char *fmt, ...) {
    char b[160]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof(b), fmt, a); va_end(a);
    String l = "[" + horaTexto() + "] " + b;
    Serial.println(l);
    xSemaphoreTake(mtxLog, portMAX_DELAY);
    reg.linhas[reg.seq % LOG_LINHAS] = l; reg.seq++;
    xSemaphoreGive(mtxLog);
}

// ---------------- histórico ----------------
constexpr int HIST_MAX = 20;
struct ItemHist {
    uint32_t quando;        // hora real (epoch) se o celular já informou; senão 0
    char modelo[10];
    uint16_t cargas;
    uint8_t saude;
    uint8_t romId[8];
    uint16_t mv;            // tensão total em mV
};
struct Historico { uint8_t n = 0; ItemHist it[HIST_MAX]; };   // it[0] = mais recente
extern Historico hist;

inline void carregarHist() { Preferences p; p.begin("obi-hist", true); size_t s = p.getBytes("h", &hist, sizeof(hist)); p.end(); if (s != sizeof(hist) || hist.n > HIST_MAX) hist = Historico(); }
inline void salvarHist() { Preferences p; p.begin("obi-hist", false); p.putBytes("h", &hist, sizeof(hist)); p.end(); }
inline void apagarHist() { hist = Historico(); salvarHist(); }

// Registra a bateria lida. A mesma bateria seguida só atualiza a entrada.
inline void registrarHist(const Estado &e) {
    ItemHist n{}; n.quando = horaValida() ? (uint32_t)time(nullptr) : 0;
    strlcpy(n.modelo, e.b.model, sizeof(n.modelo)); n.cargas = e.b.chargeCount; n.saude = e.saude;
    memcpy(n.romId, e.b.romId, 8); n.mv = (uint16_t)(e.b.packVoltage * 1000);
    if (hist.n && memcmp(hist.it[0].romId, n.romId, 8) == 0) hist.it[0] = n;
    else { memmove(&hist.it[1], &hist.it[0], sizeof(ItemHist) * (HIST_MAX - 1)); hist.it[0] = n; if (hist.n < HIST_MAX) hist.n++; }
    salvarHist();
}

// ---------------- backups da memória da bateria ----------------
constexpr int BKP_MAX = 8;
struct Backup {
    uint16_t numero;
    uint32_t quando;
    char modelo[10];
    uint16_t cargas;
    uint8_t dados[40];      // ROM ID (8) + mensagem (32)
};
struct Backups { uint16_t proximo = 1; uint8_t n = 0; Backup b[BKP_MAX]; };   // b[0] = mais recente
extern Backups bkps;

inline void carregarBkp() { Preferences p; p.begin("obi-bkp", true); size_t s = p.getBytes("b", &bkps, sizeof(bkps)); p.end(); if (s != sizeof(bkps) || bkps.n > BKP_MAX) bkps = Backups(); }
inline void salvarBkp() { Preferences p; p.begin("obi-bkp", false); p.putBytes("b", &bkps, sizeof(bkps)); p.end(); }

// Salva a última leitura boa como backup. Devolve o número ou 0 se não há bateria.
inline uint16_t criarBackup() {
    Estado e = copiaEstado();
    if (!e.presente) return 0;
    Backup k{}; k.numero = bkps.proximo++; k.quando = horaValida() ? (uint32_t)time(nullptr) : 0;
    strlcpy(k.modelo, e.b.model, sizeof(k.modelo)); k.cargas = e.b.chargeCount;
    memcpy(k.dados, e.b.romId, 8); memcpy(k.dados + 8, e.b.raw, 32);
    memmove(&bkps.b[1], &bkps.b[0], sizeof(Backup) * (BKP_MAX - 1)); bkps.b[0] = k; if (bkps.n < BKP_MAX) bkps.n++;
    salvarBkp();
    logf("Backup #%u salvo (%s, %u cargas)", k.numero, k.modelo, k.cargas);
    return k.numero;
}

inline String dataCurta(uint32_t epoch) {
    if (!epoch) return "--/--";
    time_t t = epoch; struct tm tm; localtime_r(&t, &tm); char b[8]; strftime(b, sizeof(b), "%d/%m", &tm); return b;
}

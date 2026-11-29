// Configurações do aparelho, guardadas na memória da C3 (sobrevivem ao desligar).
#pragma once
#include <Arduino.h>
#include <Preferences.h>

struct Config {
    String ssid = "Makita-OBI";
    String senha = "12345678";
    uint8_t ip[4] = {192, 168, 4, 1};
    bool wifi = true;
    uint8_t brilho = 3;     // 0..3  (25/50/75/100%)
    uint8_t bipe = 0;       // 0 ligado, 1 só alertas, 2 mudo
    bool led = true;
    uint8_t leitura = 1;    // 0: 1 s, 1: 3 s, 2: 10 s, 3: manual
    uint8_t apagar = 1;     // 0: 2 min, 1: 5 min, 2: 10 min, 3: nunca
    uint8_t estilo = 0;     // 0 lista, 1 carrossel
};

extern Config cfg;

static const char *TXT_BRILHO[] = {"25%", "50%", "75%", "100%"};
static const char *TXT_BIPE[] = {"ligado", "alertas", "mudo"};
static const char *TXT_LEITURA[] = {"1 s", "3 s", "10 s", "manual"};
static const uint32_t MS_LEITURA[] = {1000, 3000, 10000, 0};
static const char *TXT_APAGAR[] = {"2 min", "5 min", "10 min", "nunca"};
static const uint32_t MS_APAGAR[] = {120000, 300000, 600000, 0};
static const char *TXT_ESTILO[] = {"lista", "carrossel"};

inline String ipTexto() { return String(cfg.ip[0]) + "." + cfg.ip[1] + "." + cfg.ip[2] + "." + cfg.ip[3]; }

inline void carregarConfig() {
    Preferences p; p.begin("obi", true);
    cfg.ssid = p.getString("ssid", cfg.ssid);
    cfg.senha = p.getString("senha", cfg.senha);
    p.getBytes("ip", cfg.ip, 4);
    cfg.wifi = p.getBool("wifi", cfg.wifi);
    cfg.brilho = p.getUChar("brilho", cfg.brilho);
    cfg.bipe = p.getUChar("bipe", cfg.bipe);
    cfg.led = p.getBool("led", cfg.led);
    cfg.leitura = p.getUChar("leitura", cfg.leitura);
    cfg.apagar = p.getUChar("apagar", cfg.apagar);
    cfg.estilo = p.getUChar("estilo", cfg.estilo);
    p.end();
    // Valores fora da faixa voltam ao padrão
    Config d;
    if (cfg.ssid.length() < 1 || cfg.ssid.length() > 32) cfg.ssid = d.ssid;
    if (cfg.senha.length() < 8 || cfg.senha.length() > 63) cfg.senha = d.senha;
    if (cfg.ip[0] == 0 || cfg.ip[3] == 0 || cfg.ip[3] == 255) memcpy(cfg.ip, d.ip, 4);
    if (cfg.brilho > 3) cfg.brilho = d.brilho;
    if (cfg.bipe > 2) cfg.bipe = d.bipe;
    if (cfg.leitura > 3) cfg.leitura = d.leitura;
    if (cfg.apagar > 3) cfg.apagar = d.apagar;
    if (cfg.estilo > 1) cfg.estilo = d.estilo;
}

inline void salvarConfig() {
    Preferences p; p.begin("obi", false);
    p.putString("ssid", cfg.ssid);
    p.putString("senha", cfg.senha);
    p.putBytes("ip", cfg.ip, 4);
    p.putBool("wifi", cfg.wifi);
    p.putUChar("brilho", cfg.brilho);
    p.putUChar("bipe", cfg.bipe);
    p.putBool("led", cfg.led);
    p.putUChar("leitura", cfg.leitura);
    p.putUChar("apagar", cfg.apagar);
    p.putUChar("estilo", cfg.estilo);
    p.end();
}

inline void restaurarPadrao() {
    Preferences p; p.begin("obi", false); p.clear(); p.end();
    cfg = Config();
}

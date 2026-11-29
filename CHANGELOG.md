# Makita OBI: histórico de versões

O formato segue [versionamento semântico](https://semver.org/lang/pt-BR/): `MAIOR.MENOR.CORREÇÃO`.

## [0.1.0] - 29/11/2026

Primeira versão que lê a bateria de verdade.

### Hardware
- Ligação 1: tela OLED SH1106 com giratório, BACK e CONFIRM, LED bicolor e buzzer (ver `LIGACAO-1-TELA-LED-BUZZER.md`).
- Ligação 2: bateria Makita (conector laranja, fio 2 = DATA no GPIO3, fio 6 = ENABLE no GPIO4, 4K7 nos dois, GND no − grande).

### Firmware (`firmware-obi-esp32`, baseado no obi-esp32)
- Cria a própria rede Wi-Fi **OpenBatteryInfo** (192.168.4.1), sem roubar a internet do PC ou do celular.
- Corrigido: o pino DATA não era configurado como entrada digital, e a C3 nunca ouvia a bateria.
- Corrigido: a capacidade era lida do byte errado (agora 3,0 Ah na BL1830B).
- Leitura confirmada em dobro: só vale quando duas leituras seguidas são iguais.
- Tela OLED com 3 páginas, LED verde/vermelho, bipe e botões (`src/tela.h`).
- Diagnóstico da linha em `/api/diag`.

### Prévias aprovadas para a 0.2.0
- Site novo (PC e celular), no visual do File Explorer.
- Menu completo do aparelho; tela inicial escolhida: **versão F (estilo celular)**.
- Nome do aparelho: **Makita OBI**.

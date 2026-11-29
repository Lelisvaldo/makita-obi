# Makita OBI: histórico de versões

O formato segue [versionamento semântico](https://semver.org/lang/pt-BR/): `MAIOR.MENOR.CORREÇÃO`.

## [0.2.0] - 29/11/2026

Menu completo na tela, site novo e Wi-Fi configurável. **Continua só lendo a bateria.**

### Aparelho
- Tela inicial "estilo celular" (versão F das prévias): tensão grande, bateria com %, atalhos dos botões.
- Partida animada, tela "Encaixe a bateria" animada, barra de seleção deslizando, menu em lista ou carrossel.
- Telas: Células, Temperaturas, Saúde (anel), Detalhes, Histórico, Backup, LEDs da bateria, Wi-Fi (status + QR code), edição de nome/senha/IP com o giratório, Configurações, Sobre e teste de botões.
- Destravar e Zerar aparecem como "em breve" (gravam na bateria; só depois de testados).
- Configurações guardadas na C3: brilho, bipe, LED, intervalo de leitura, apagar tela, estilo do menu, restaurar padrão (segurar BACK 10 s).

### Site (http://192.168.4.1)
- Visual do File Explorer (Files-Lab), menu lateral no PC e abas no celular.
- Painel, Células, Detalhes (com os 32 bytes), Histórico com data e hora, Backup com download do `.bin`, LEDs da bateria, Wi-Fi, Configurações.
- Debug: **tela do aparelho ao vivo** com botões remotos, registro com letra ajustável, copiar/limpar e teste da linha.

### Firmware
- Leitura numa tarefa própria: tela e site não travam enquanto lê.
- Tensões e temperaturas também conferidas em dobro (antes um bit trocado derrubava a saúde para 66%).
- O método antigo (chip F0513) só é usado em baterias que responderam o modelo por ele.
- Histórico (20) e backups (8) guardados na C3. Relógio acertado pelo navegador (horário de Brasília).
- Rede Wi-Fi agora se chama **Makita-OBI** (senha `12345678`), sem rota de internet.
- Removida a rota `/api/reset` do original, que **gravava** na bateria (comando DA 04).
- Partição de 3 MB para o programa (sem atualização pelo Wi-Fi).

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

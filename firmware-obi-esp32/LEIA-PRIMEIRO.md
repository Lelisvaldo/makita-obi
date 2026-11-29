# Firmware do Makita OBI

Esta pasta começou como cópia do [obi-esp32](https://github.com/appositeit/obi-esp32) (MIT), mas foi bastante modificada. O `README.md` desta pasta é o original, em inglês, e **está desatualizado**. Use a documentação da raiz do projeto: `README.md`, `COMO-USAR.md` e `CHANGELOG.md`.

| Arquivo | O que faz |
|---|---|
| `src/main.cpp` | Protocolo da bateria, tarefa de leitura, Wi-Fi e ponte serial |
| `src/ui.h` | Tela OLED, menu, botões, LED e buzzer |
| `src/web.h` · `src/web_pagina.h` | API e página do site |
| `src/dados.h` · `src/config.h` · `src/armazem.h` | Dados, configurações, histórico, backups e registro |
| `src/icones.h` | Ícones 12×12, gerados por `tools/gerar_icones.py` a partir de `previa/oled.js` |

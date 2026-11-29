# Makita OBI

Leitor de bolso para baterias **Makita 18V LXT**, open source. Encaixa na bateria, mostra numa tela OLED e no celular (Wi-Fi) tudo o que ela guarda: modelo, tensão de cada célula, número de cargas, temperaturas, erros e se está travada. Feito com **ESP32-C3 SuperMini**, tela OLED 1,3" com botão giratório, LED bicolor e buzzer. Inspirado no PowerDiag D1L SE OLED.

> 🇬🇧 *Open-source pocket reader for Makita 18V LXT batteries (ESP32-C3 + 1.3" OLED + rotary encoder). Shows model, cell voltages, charge count, temperatures, errors and lock state on the OLED and on a phone over Wi-Fi. Docs are in Brazilian Portuguese. MIT licensed.*

**Versão atual:** veja o `CHANGELOG.md`. **Licença:** MIT (veja `LICENSE` e `OPEN-SOURCE.md`).

> ⚠️ Projeto amador. Mexer em bateria de lítio tem risco. Leia o aviso em `OPEN-SOURCE.md` antes de montar.

## 📁 Estrutura

| Pasta / arquivo | O que tem |
|---|---|
| `COMO-USAR.md` | **Manual:** botões, menu, site e o que cada número significa |
| `PLANO-DO-APARELHO.md` | Funções, pinos, alimentação e plano para zerar contadores |
| `LIGACAO-1-TELA-LED-BUZZER.md` | Montagem da tela, LED e buzzer |
| `LIGACAO-2-BATERIA.md` | Ligação da bateria Makita e o que foi corrigido |
| `LISTA-DE-MATERIAL.md`, `SEPARAR-NA-MESA.md` | Peças |
| `hardware/` | Placa própria (KiCad): esquema, lista de peças e, depois, o desenho da placa |
| `firmware-obi-esp32/` | Firmware do aparelho (PlatformIO) |
| `teste-hardware/` | Programa de teste da tela, botões, LED e buzzer |
| `diag-makita/` | Diagnóstico da linha DATA/ENABLE da bateria |
| `previa/` | Prévias do menu do aparelho e do site |
| `fotos/` | Fotos das peças e desenhos das ligações |

**Caixa impressa em 3D:** usamos a caixa "OBI Housing V1" de Maurice Mikkers como base. Ela não vem neste repositório porque não encontramos a licença do autor; procure pelo nome no Printables/Thingiverse.

## 📶 Wi-Fi do aparelho

Rede **`Makita-OBI`**, senha **`12345678`**, site em **http://192.168.4.1** (dá para mudar tudo no menu ou no site).

## ⌨️ Gravar o firmware

Precisa do [PlatformIO](https://platformio.org/). Dentro da pasta do projeto:

```powershell
cd firmware-obi-esp32
```

```powershell
pio run -e esp32c3_web -t upload --upload-port COM3
```

Troque `COM3` pela porta em que a sua C3 aparecer.

## 🖼️ Prévias

As prévias em `previa/` usam as mesmas fontes do firmware (biblioteca U8g2). Gere o arquivo de fontes uma vez, depois de compilar qualquer projeto que use U8g2:

```powershell
python previa/gerar-fontes.py teste-hardware/.pio/libdeps/c3/U8g2/src/clib/u8g2_fonts.c previa/fontes-u8g2.js
```

## 📜 Origem e créditos

Veja `OPEN-SOURCE.md`.

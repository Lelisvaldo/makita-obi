# Makita OBI: projeto open source

O Makita OBI é **open source sob a licença MIT**. Você pode usar, copiar, mudar, montar e até vender, desde que mantenha o aviso de copyright e a licença (arquivo `LICENSE`).

## ⚠️ Aviso de segurança

| Risco | O que significa |
|---|---|
| **Bateria de lítio** | Uma bateria Makita 18V guarda muita energia. Curto-circuito nos contatos grandes (+ e −) pode esquentar, derreter fios ou pegar fogo. **Nunca ligue o + grande da bateria direto na ESP32.** |
| **Ler é seguro** | As versões atuais **só leem** a bateria. Não gravam nada nela. |
| **Destravar e zerar** | Quando entrarem, essas funções **gravam na memória da bateria**. Uma gravação errada pode inutilizar a bateria de vez. Baterias com chip F0513 (tipo 5) não aceitam gravação, e o aparelho vai bloquear a opção nelas. |
| **Zerar não conserta** | Zerar o contador não recupera células gastas. Uma bateria travada por defeito real (célula fraca, curto) pode ser perigosa de usar. |
| **Sem garantia** | O software é fornecido "como está", sem garantia (veja `LICENSE`). Use por sua conta e risco. |

## 📜 Créditos

| Projeto | Autor | Licença | O que usamos |
|---|---|---|---|
| [Open Battery Information](https://github.com/mnh-jansson/open-battery-information) | Martin Jansson | MIT | Protocolo das baterias Makita (comandos e campos) |
| [obi-esp32](https://github.com/appositeit/obi-esp32) | Jem | MIT | Base do firmware, a partir do commit `40c18d7` (01/01/2026) |
| [OneWire](https://github.com/PaulStoffregen/OneWire) | Paul Stoffregen e outros | Licença própria, permissiva | Comunicação 1-Wire, com ajustes de tempo para a Makita (`lib/MakitaOneWire`) |
| [U8g2](https://github.com/olikraus/u8g2) | Oliver Kraus | BSD-2-Clause (fontes com licenças próprias) | Tela OLED e fontes |
| [VisualGadget/makita_obi](https://github.com/VisualGadget/makita_obi), [PocketOBI](https://github.com/TheRepairforge/PocketOBI), [sdzakic/makita-battery-monitor](https://github.com/sdzakic/makita-battery-monitor) | vários | — | Referência de pinagem e do plano de backup/zerar |

## 🔄 O que mudamos em relação ao obi-esp32

Veja o `CHANGELOG.md`. Em resumo: rede Wi-Fi própria, pino DATA corrigido para a ESP32-C3, byte da capacidade corrigido, leitura conferida em dobro, tela OLED com menu, LED, buzzer e site novo.

## 🚫 O que não está no repositório

| Item | Por quê |
|---|---|
| Arquivos STL da caixa "OBI Housing V1" (Maurice Mikkers) | Não encontramos a licença do autor. Baixe direto da fonte |
| Fotos de anúncios de lojas | Pertencem às lojas |
| `previa/fontes-u8g2.js` | É gerado a partir da U8g2 pelo `previa/gerar-fontes.py` |

## 🤝 Contribuir

Veja o `CONTRIBUTING.md`.

Makita é marca registrada da Makita Corporation. Este projeto não tem ligação com a Makita.

# Leitor de bateria Makita 18V: lista de material

Aparelho autônomo: espeta na bateria, lê pela tela OLED com o botão giratório e também pelo celular via Wi-Fi.

Atualizado em 29/11/2026: entraram as peças para medir a tensão e ligar pela bateria Makita. Inventário de compras fica só na cópia local (`privado/`).

## ✅ Já tenho

| Item | Qtd | Situação |
|---|---|---|
| Conector de carregador Makita (a ponta amarela) | 2 | Em casa |
| ESP32-C3 SuperMini (HW-466B) | 6 | ✅ Chegou. Placa principal |
| ESP32-C6 SuperMini (tem carregador de LiPo embutido) | 2 | Em casa |
| ESP32 DevKitC, NodeMCU ESP8266 e Arduino UNO R3 | 2 + 2 + 1 | Em casa (compras de 2021 e 2025). Bons para testar na bancada antes das C3 chegarem |
| Módulo OLED 1,3" SH1106 com botão giratório (EC11) e botões BACK/CONFIRM | **2** | Em casa |
| Módulo carregador TP4056 **com proteção** (micro USB, saídas B+/B- e OUT+/OUT-) | 1+ | ✅ Achado na caixa (29/11/2026) |
| Step-down **MP1584EN** (mini, ajustável) | 1+ | ✅ Achado na caixa. Ajuste para 5 V no multímetro **antes** de ligar na ESP32 |
| Outros módulos na caixa: LM2596 (step-down grande), MT3608 e XL6009 (step-up), J5019 (carregador + step-up), gatilho USB-C PD | — | Não vão no aparelho. O MP1584 faz o mesmo que o LM2596 e é bem menor |
| Kit de resistores 600 peças, 30 valores (inclui 4,7 kΩ) | 1 | Em casa |
| Protoboard MB-102 830 pontos + módulo de energia | 1 | Comprado em 2021 |
| Jumpers (flexíveis, rígidos, em U e de 24 AWG) | vários kits | Em casa |
| Fio 30 AWG estanhado, 8 cores, 250 m | 1 rolo | Em casa. Serve para todas as ligações (ver dicas abaixo) |
| Cabo USB-C de dados | vários | Em casa |
| Baterias LiPo, de celular e de vape, e carregador | várias | Em casa. A de vape precisa do TP4056 com proteção |
| Caixa OBI impressa em 3D (protótipo para testar o encaixe) | 1 | Impressão encomendada. Confira as peças: **1 carcaça + tampa** (a imagem dele tinha 2 carcaças) |

## 🛒 Falta comprar

### Essencial

| Item | Qtd | Para quê | Observação |
|---|---|---|---|
| Terminais tipo espada (fêmea), pequenos | 1 pacote | Ligar os fios nos pinos do conector Makita | Confira se encaixam nos pinos do seu conector amarelo. Com o fio 30 AWG, **solde** no terminal em vez de crimpar |
| Termo-retrátil fino (1 a 2 mm) | 1 kit | Isolar as emendas | Não achei nos pedidos |
| Chave liga/desliga mini (tipo SS12D00) | 1 | Desligar para não esgotar a bateria | Não achei nos pedidos |

### Para medir a tensão e ligar pela bateria Makita (ver [PLANO-DO-APARELHO.md](PLANO-DO-APARELHO.md))

| Item | Qtd | Para quê | Observação |
|---|---|---|---|
| Diodo Schottky **1N5819** | 2 | Escolher sozinho entre a bateria Makita e a LiPo, sem uma carregar a outra | Costuma vir em pacote de 10 a 20 |
| Diodo zener **3,3 V** (BZX55C3V3 ou BZT52C3V3) | 2 | Proteger a entrada de medição (ADC) da ESP32 se o divisor falhar | Costuma vir em pacote. Os resistores do divisor (100 kΩ e 10 kΩ) você já tem na caixa |

### Opcional

| Item | Para quê |
|---|---|
| Placa ilhada (perfurada) pequena | Montagem final soldada, antes de pensar em placa fabricada |
| Parafusos M2 curtos + porcas | Fixar o módulo da tela na caixa (confira o diâmetro dos furos do módulo) |

## 🔌 Dicas sobre o material que já está em casa

**Fio 30 AWG (rolo de 250 m, tipo wire-wrap):**
- Serve bem para todos os sinais (DATA, ENABLE, tela, botão giratório), que têm corrente quase zero.
- Também aguenta a alimentação da bateria para a ESP32, desde que o fio seja curto (poucos centímetros). Se quiser folga, use **dois fios juntos** no positivo e no negativo.
- O isolamento é fino e derrete fácil: use o ferro na temperatura mais baixa que solde bem e encoste rápido.
- Use as cores como padrão: vermelho = positivo, preto = negativo, e cores diferentes para DATA e ENABLE.

**Bateria:**
- Use uma de **uma célula (3,7 V)**. Algo entre 150 e 1.100 mAh basta.
- Sem placa de proteção própria (caso da bateria de vape), ela passa pelo **TP4056 com proteção**.
- Meça antes: acima de 3,0 V está ok. Abaixo de 2,5 V, estufada ou com mais de uma célula (7,4 V), não use.

**Para começar já, sem esperar as C3:**
- **Arduino UNO R3**: roda o OBI original do vídeo pelo navegador do PC. Bom para confirmar a ligação na bateria.
- **ESP32-C6, DevKitC ou NodeMCU**: testam o firmware Wi-Fi (obi-esp32) na protoboard.

## ⚠️ Lembretes

- O **B+ (18 V) da bateria Makita nunca vai direto na ESP32**. Ele só pode ir para a entrada do step-down e para o resistor de 200 kΩ do divisor. Os outros fios da bateria são DATA, ENABLE e B-.
- Antes de soldar, teste tudo na protoboard.
- Quando as placas e as peças chegarem, o próximo passo é gravar o programa e testar numa bateria.

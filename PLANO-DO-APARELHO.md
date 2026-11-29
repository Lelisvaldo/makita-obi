# Makita OBI: plano de funções

Inspirado no **PowerDiag D1L SE OLED** (powerdiag.jp, ¥ 7.280), que aparece no vídeo "How to Clear Makita Battery Data" do canal Tools & Stuff. A diferença é que o nosso usa o que você já tem: **ESP32-C3 + módulo OLED 1,3" com botão giratório**.

Atualizado em 29/11/2026.

## 🔍 O que o PowerDiag faz (visto no vídeo e no site)

| Função | PowerDiag D1L SE OLED |
|---|---|
| Tensão da bateria na hora em que encaixa | ✅ |
| Modelo da bateria (ex.: BL1850) | ✅ |
| Número de recargas | ✅ |
| Tensão de cada célula | ✅ (detecta 4 ou 5 células) |
| Temperatura interna | ✅ |
| Se está bloqueada e destravar | ✅ Segurando o botão |
| Zerar a memória (recargas, histórico, ferramentas usadas) | ✅ "Hold to CLEAR DATA" |
| Alimentação | Pela própria bateria Makita, sem pilha |
| LED de status | RGB: verde normal, vermelho/verde bloqueada |
| Desliga sozinho | Depois de 5 minutos parado |

## 🧩 A base que já existe, de código aberto

O fabricante publicou o **PowerDiag OBI** com licença **MIT** (github.com/PowerDiag/powerdiag-obi). É um fork do OBI original e já tem os comandos prontos para:

- Ler modelo, data de fabricação, número de recargas e se está bloqueada
- Ler a tensão de cada célula
- Ler a temperatura das células e do MOSFET
- Destravar (apagar os erros que bloqueiam a bateria)

**O "zerar a memória" não está pronto no código aberto do PowerDiag**, mas outros projetos abertos já mostram como fazer (ver abaixo).

## 🧹 Zerar recargas e histórico: como fazer

O que outros projetos abertos já descobriram:

| Projeto (GitHub) | O que mostra |
|---|---|
| **VisualGadget/makita_obi** | Lê e **grava a memória inteira** da bateria (o "frame"), com backup antes e restauração depois. E registrou que, numa **BL1850**, o comando comum de destravar (`DA 04`) **também zerou as recargas** (de 35 para 0) e o índice de desgaste |
| **synrais/Makita-LXT-Battery-Monitor-Unlocker** | Documenta onde fica cada informação dentro do frame (recargas, descarga excessiva, sobrecarga, histórico) e como recalcular os códigos de verificação (CS0 e CS2) depois de alterar |
| **TheRepairforge/PocketOBI** | Também regrava o frame e recalcula a verificação, com a mesma ESP32-C3 que vamos usar |

Como vai funcionar no nosso:

1. Lê o frame e **salva o backup** antes de tudo.
2. Zera os contadores (recargas, descarga excessiva, sobrecarga) e recalcula a verificação.
3. Grava, lê de novo e confere.
4. Se algo der errado, **restaura o backup**.

**Limites:**
- Baterias com chip **F0513 (tipo 5)** são **só leitura** em todos esses projetos. Gravar nelas pode matar a bateria de vez. O aparelho vai detectar o tipo e bloquear a opção nelas.
- A **data de fabricação não muda**. O PowerDiag também não apaga essa data, como mostra o vídeo. Então um BTC04 ainda mostra a idade real da bateria.
- Zerar o contador **não recupera as células**. A bateria continua com o desgaste que tinha.
- Primeiro teste numa bateria que você aceite perder.

## 📱 Nosso aparelho: o que vai ter

| Função | Tem? | Como fica na prática |
|---|---|---|
| Tensão ao encaixar | ✅ | Divisor de tensão no ADC da ESP32 (mesma ideia do PowerDiag OBI) |
| Modelo, data de fabricação, recargas | ✅ | Tela "Info" |
| Tensão de cada célula, com a diferença entre elas | ✅ | Tela "Células", com barrinhas |
| Temperatura | ✅ | Tela "Info" |
| Bloqueada? Destravar | ✅ | Menu "Destravar", com confirmação no botão |
| Ver pelo celular | ✅ | Wi-Fi da ESP32 (o PowerDiag não tem) |
| Histórico das baterias lidas | ✅ | Guarda as últimas leituras na memória da ESP32 (o PowerDiag não tem) |
| Alimentar pela bateria Makita | ✅ | Step-down 18 V → 5 V, com a LiPo como reserva para bateria morta |
| Desligar sozinho | ✅ | Depois de alguns minutos parado |
| **Backup da memória da bateria** | ✅ | Antes de qualquer gravação, salva a memória da bateria (o "frame" de 32 bytes) na ESP32 e permite baixar pelo celular |
| **Restaurar o backup** | ✅ | Volta a memória ao estado salvo se algo der errado |
| **Zerar recargas e histórico** | ✅ Em quase todos os modelos | Ver a seção abaixo |

## 🎛️ Como o botão giratório vai funcionar

| Ação | O que faz |
|---|---|
| Girar | Troca de tela: Tensão → Info → Células → Destravar → Backup → Zerar histórico → Wi-Fi |
| Apertar o giratório | Lê a bateria ou entra na opção |
| Segurar CONFIRM (2 s) | Confirma destravar ou zerar. Zerar pede uma segunda confirmação |
| BACK | Volta para a tela inicial |

## 📌 Ligação dos pinos na ESP32-C3 SuperMini (HW-466B)

A medição de tensão só funciona nos pinos 0 a 4 (ADC). Por isso o botão giratório saiu dos pinos 0 e 1, que estavam no plano anterior.

| Ligação | Pino da C3 | Observação |
|---|---|---|
| Makita DATA | GPIO3 | Resistor 4,7 kΩ (4K7) para 3,3 V |
| Makita ENABLE | GPIO4 | Resistor 4,7 kΩ (4K7) para 3,3 V |
| Tensão da bateria (divisor) | GPIO1 | 100 kΩ do B+ até o pino, 10 kΩ do pino até o GND. 21 V viram 1,9 V |
| Tela SDA | GPIO5 | |
| Tela SCL | GPIO6 | |
| Giratório PSH (apertar) | GPIO8 | Pino de partida da placa (ver aviso abaixo) |
| Botão BAK (BACK) | GPIO2 | Pino de partida da placa (ver aviso abaixo) |
| Botão CON (CONFIRM) | GPIO9 | É o mesmo pino do botão BOOT (ver aviso abaixo) |
| Giratório TRA | GPIO20 | |
| Giratório TRB | GPIO21 | |
| LED bicolor, cor 1 | GPIO7 | Resistor de 330 Ω (330R) em série |
| LED bicolor, cor 2 | GPIO10 | Resistor de 330 Ω (330R) em série |
| LED bicolor, perna comum | G (GND) | O LED é de **cátodo comum** (testado no LCR-P1 em 29/11/2026: Vf 1,88 V e 1,69 V) |
| Buzzer (bipe) | GPIO0 | Opcional. Buzzer pequeno: se for passivo, passe por um transistor |
| Tela VCC / GND | 3V3 / G | |

> ⚠️ **Aviso:** os três botões (BACK, apertar o giratório e CONFIRM) ficam nos pinos que a placa lê na hora de ligar. Funciona normal, **desde que nenhum botão esteja apertado no momento em que o aparelho liga**. O LED foi para os pinos 7 e 10, que não têm essa restrição.

## 🔋 Alimentação (com os módulos que você já tem)

| Caminho | Ligação |
|---|---|
| Pela bateria Makita | B+ → **MP1584** (ajustado em 5 V) → diodo 1N5819 → pino **5V** da C3 |
| Pela LiPo | LiPo → **TP4056 com proteção** (B+/B-) → OUT+ → chave liga/desliga → diodo 1N5819 → pino **5V** da C3 |
| Terra | B- da Makita, OUT- do TP4056 e G da C3, todos juntos |

Os dois diodos deixam o aparelho usar a fonte que estiver mais forte, sem uma fonte empurrar corrente na outra. A C3 aceita de 3,5 V a 5 V no pino 5V, então a LiPo funciona direto, **sem step-up**.

## 🔌 O que muda no hardware

| Peça | Por quê | Já tem? |
|---|---|---|
| Divisor de tensão (100 kΩ + 10 kΩ) e diodo zener de 3,3 V | Medir a tensão da bateria sem queimar a ESP32 | Resistores sim (caixa tem 100K e 10K). Zener **falta** |
| Step-down MP1584 (18 V → 5 V) | Ligar o aparelho com a própria bateria Makita | **Falta** (já estava como opcional na lista) |
| Diodo Schottky (ex.: 1N5819) | Escolher sozinho entre a bateria Makita e a LiPo | **Falta** |

> ⚠️ O ADC da ESP32 aguenta no máximo ~3,3 V e mede melhor até ~2,5 V. Com 100 kΩ + 10 kΩ, a bateria cheia (21 V) chega ao pino como 1,9 V, dentro da faixa.

## 🗺️ Ordem de montagem

1. **Protoboard com a C6 ou a C3:** ler a bateria com o firmware obi-esp32 pelo celular (Wi-Fi).
2. **Tela e botão:** menu no OLED usando os comandos do PowerDiag OBI.
3. **Medir a tensão e alimentar pela bateria Makita:** divisor e step-down.
4. **Caixa:** desenhada em cima da caixa OBI impressa como protótipo.

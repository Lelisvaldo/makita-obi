# Ligação 1: tela, botões, LED e buzzer

Primeira montagem na protoboard. **Ainda não liga nada na bateria Makita.**

Atualizado em 29/11/2026: cada fio tem uma cor só, e os resistores encaixam direto na fileira do pino da C3. Com isso, os jumpers do LED e do buzzer deixaram de existir.

<img src="fotos/ligacao-bancada.png" width="100%">

## 🗺️ Mapa fio por fio

**Como achar o furo:** cada pino da C3 ocupa uma **fileira** (linha atravessada). Os 5 furos da mesma fileira, do mesmo lado do canal do meio, são ligados entre si. "Fileira do pino 5" é qualquer furo livre dessa fileira, do lado do pino.

**Pinos da C3 (com o USB para baixo):**
- Coluna da esquerda, de cima para baixo: **0, 1, 2, 3, 4, 3V, G, 5V**
- Coluna da direita, de cima para baixo: **21, 20, 10, 9, 8, 7, 6, 5** (confira os números impressos)

### Energia

| Nº | Cor do fio | De | Para |
|---|---|---|---|
| A | 🔴 vermelho | fileira do pino **3V** da C3 | trilho **+** esquerdo |
| B | ⚫ preto | fileira do pino **G** da C3 | trilho **−** esquerdo |
| C | ⚫ preto | trilho **−** esquerdo (embaixo) | trilho **−** direito (embaixo) |
| 1 | 🔴 vermelho | **VCC** da tela | trilho **+** esquerdo |
| 2 | ⚫ preto | **GND** da tela | trilho **−** esquerdo |

### Tela e botões

| Nº | Cor do fio | Pino da tela | Pino da C3 | Lado da C3 |
|---|---|---|---|---|
| 3 | 🔵 azul | **SDA** | **5** | direita (embaixo) |
| 4 | 🟡 amarelo | **SCL** | **6** | direita |
| 5 | ⚪ cinza | **TRA** | **20** | direita |
| 6 | ⬜ branco | **TRB** | **21** | direita (em cima) |
| 7 | 🟠 laranja | **PSH** | **8** | direita |
| 8 | 🟣 roxo | **BAK** | **2** | **esquerda** |
| 9 | 🟤 marrom | **CON** | **9** | direita |

### LED bicolor (resistor encaixado direto, sem jumper)

| Peça | Uma ponta | Outra ponta |
|---|---|---|
| Resistor **330R** nº 1 | fileira do pino **7** (lado direito) | fileira livre logo acima da C3, lado direito (**fileira 53** no desenho) |
| Resistor **330R** nº 2 | fileira do pino **10** (lado direito) | outra fileira livre acima (**fileira 52** no desenho) |
| Fio **vermelho** do LED | fileira do resistor nº 1 | — |
| Fio **verde** do LED | fileira do resistor nº 2 | — |
| Fio **preto** do LED (comum) | trilho **−** direito | — |

> As cores dos fios do LED estão **supostas**: vermelho e verde para as cores, preto para o comum. Se o comum não for o preto (o fio que estava no **furo 2** do testador), troque.

### Buzzer (resistor encaixado direto, sem jumper)

| Peça | Uma ponta | Outra ponta |
|---|---|---|
| Resistor **100R** | fileira do pino **0** (lado esquerdo) | fileira livre acima, lado esquerdo (**fileira 52** no desenho) |
| Fio **vermelho** do buzzer | fileira do resistor 100R | — |
| Fio **preto** do buzzer | trilho **−** esquerdo | — |

> Resistor não tem lado: pode encaixar de qualquer jeito. Dobre as pernas para alcançar a fileira de cima.

## ⚠️ Antes de começar

- **Monte com tudo desligado.**
- **O conector da tela está sem pinos.** Solde uma **barra de 9 pinos macho** no módulo, ou solde os fios direto nos furos.
- **Alimentação, escolha uma:**
  - **Só pelo USB do PC (mais simples):** tire o módulo MB-102 da protoboard.
  - **Pela MB-102:** os **dois jumpers amarelos em 3.3**, conferidos com o multímetro (~3,3 V nos dois lados). Sempre que a C3 estiver no USB do PC, **tire o fio A**. O fio C (GND dos dois lados) pode ficar.

## ✅ Conferir antes de ligar

- [ ] Nenhum fio liga **+** direto no **−** (curto).
- [ ] Se usar a MB-102: os dois lados marcam **~3,3 V** no multímetro.
- [ ] Fio preto do LED no **−**.
- [ ] Os dois resistores do LED são de **330R** (gaveta "330R").
- [ ] O resistor do buzzer é de **100R** (gaveta "100R").
- [ ] **Nenhum botão apertado** na hora de ligar.

## 🔌 Ligar e testar

1. Ligue a C3 no PC com o **cabo USB-C de dados** (com a MB-102, tire o fio A antes).
2. Me avise: eu gravo o **programa de teste**, que já está pronto e compilado em `makita-obi/teste-hardware`.
3. O que deve acontecer:

| O que fazer | O que deve aparecer |
|---|---|
| Ao ligar | O LED acende uma cor, depois a outra, depois as duas, e o buzzer bipa |
| Girar o botão | O número "Giratorio" muda na tela e o LED troca de cor |
| Apertar o giratório | **PSH: ON** na tela e um bipe |
| Apertar BACK | **BAK: ON** e um bipe mais grave |
| Apertar CONFIRM | **CON: ON** e um bipe mais agudo |

## 🔌 Esquema elétrico (quem liga com quem)

<img src="fotos/ligacao-tela-led-buzzer.svg" width="100%">

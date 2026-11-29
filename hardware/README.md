# Makita OBI: placa v1 com módulos (rascunho 0.2)

Placa principal onde **os módulos que você já tem entram inteiros**, soldados por cima. A fábrica (JLCPCB) monta só os componentes extras em SMD: diodos, fusível, capacitores, resistores, LEDs, bipe e chave.

> 📌 **Estado:**
> - Esquema e placa prontos, com **todas as trilhas ligadas** e **zero erros elétricos** na verificação do KiCad.
> - As medidas dos módulos são **estimativas** (fotos e referências).
> - Quando os módulos chegarem, imprimimos o desenho em papel 1:1, você encaixa cada módulo e eu ajusto.
> - Nada é encomendado antes de tudo funcionar na protoboard.

## 🖼️ Como fica montada

<img src="imagens/montagem-iso.png" width="100%">

| Sem a tela (módulos à vista) | Vista de cima |
|---|---|
| <img src="imagens/sem-tela-iso.png" width="100%"> | <img src="imagens/sem-tela-cima.png" width="100%"> |

| De frente | Embaixo (bateria interna) |
|---|---|
| <img src="imagens/montagem-frente.png" width="100%"> | <img src="imagens/baixo.png" width="100%"> |

## 🧩 O que vai na placa

| Ref. | Peça | Quem coloca | Como |
|---|---|---|---|
| M1 | ESP32-C3 SuperMini | Você | Deitada na placa, USB-C para a borda esquerda. Solda pelos furos laterais |
| M3 | Carregador TP4056 com proteção (azul) | Você | Deitado, micro USB para a borda esquerda |
| M4 | Step-down MP1584 (verde) | Você | Deitado, **ajustar para 5,0 V antes** de soldar |
| M5 | Medidor MAX17048 | Você | Deitado pelos 6 pinos. O cabo JST dele vai para o ponto **MED+** |
| M2 | Tela OLED com giratório | Você | Nos pinos, **11 mm acima**, por cima de tudo (barra de pinos + soquete) |
| J1 | Fios do conector laranja da Makita | Você | Pontos **B+**, **DATA 2**, **EN 6**, **B−** na borda direita |
| J2 | Bateria interna | Você | Fios soldados direto nos pontos **BAT + −** (sem conector, para ficar mais baixo) |
| J3 | Fio amarelo (NTC) | Você | Opcional |
| — | Diodos, fusível, TVS, capacitores, resistores, LEDs, bipe, chave | **Fábrica** | SMD, tudo na face de cima |

### 🔩 Como soldar os módulos ("tipo BGA")

1. A placa vem com **pontos de solda** exatamente embaixo de cada furo dos módulos. A fábrica já deixa estanhado.
2. Encaixe o módulo na posição, alinhando os furos com os pontos.
3. Faça **um ponto de solda** num canto, pelo furo, para fixar.
4. Confira o alinhamento e solde os outros furos por cima, um a um.

## 🧭 Como a energia anda

```
Makita 18 V ─► fusível ─► SS34 (inversão) ─► TVS 24 V ─► MP1584 (5 V) ─► SS14 ─┐
                                                                               ├─► 5V da C3 (VSYS)
bateria interna ─► TP4056 (B+/B−) ─► OUT+ ─► chave ─► SS14 ────────────────────┤
                         ▲                                                     │
                         └───────────── IN+ (carrega pelo VSYS) ◄──────────────┘
```

| Situação | Quem alimenta | A bateria interna carrega? |
|---|---|---|
| Makita encaixada | Makita (MP1584) | ✅ Sim |
| USB-C da C3 ligado | USB | ✅ Sim |
| Micro USB do TP4056 ligado | Micro USB | ✅ Sim |
| Sem nada disso | Bateria interna (chave ligada) | — |

> ⚠️ **Medidor e proteção:** do cabo JST do MAX17048, ligue **só o fio +** no ponto MED+. O fio − fica isolado. O medidor já tem o GND pelos pinos, e ligar o − da bateria nele passaria por cima da proteção do TP4056.

## 📌 Pinos da C3 (iguais aos da protoboard)

| Pino | Ligação | Pino | Ligação |
|---|---|---|---|
| GPIO0 | Bipe (pelo transistor) | GPIO5 | SDA (tela + MAX17048) |
| GPIO1 | NTC (opcional) | GPIO6 | SCL (tela + MAX17048) |
| GPIO2 | BACK | GPIO7 | LED verde |
| GPIO3 | Makita DATA | GPIO8 | Apertar o giratório |
| GPIO4 | Makita ENABLE | GPIO9 | CONFIRM |
| 5V | VSYS (saída das fontes) | GPIO10 | LED vermelho |
| 3V3 | Tela, MAX17048, 4K7 | GPIO20 / 21 | Giratório A / B |

## 🧾 Peças SMD (a fábrica monta)

✅ = código LCSC conferido · ⏳ = falta escolher o código.

| Ref. | Peça | LCSC |
|---|---|---|
| F1 | Fusível rearmável 0,5 A (1206) | ⏳ |
| D1 | SS34 (proteção contra inversão) | C8678 |
| D2 | SMAJ24A (TVS) | C113962 ✅ |
| D3, D6 | SS14 (juntam as fontes no 5V) | C2480 |
| D7, D8 | Proteção contra estática 5 V (SOD-323) | ⏳ |
| D9, D10 | LED verde e vermelho (0603) | C72043 / C2286 |
| D11 | 1N4148WS | C2128 |
| Q2 | MMBT3904 (bipe) | C20526 |
| BZ1 | Buzzer passivo MLT-8530 | C94599 ✅ |
| SW1 | Chave liga/desliga MSK12C02 | C431540 |
| C1 | 10 µF 50 V (1206) | ⏳ |
| C2, C11, C12 | 100 nF | C14663 |
| C10 | 10 µF | C15850 ✅ |
| R6, R7 | 4K7 (DATA e ENABLE) | C23162 |
| R10, R11 | 330R (LED) | C23138 |
| R12, R13 | 1k e 10k (bipe) | C21190 / C25804 |

**Não montados** (só o espaço): R8 e R9 (4K7 do I2C, a tela já tem) e R14 (NTC).

## 🔍 Antes de encomendar, conferir

| Ponto | Situação |
|---|---|
| Medidas de **todos os módulos** (contorno e posição dos furos) | ⏳ estimadas. Imprimir o desenho 1:1, encaixar os módulos e ajustar |
| Qual lado do MP1584 é a entrada (IN) e qual é a saída (OUT) | ⏳ desenhei a entrada à direita. Conferir a serigrafia do módulo |
| Altura da tela (11 mm) | ⏳ depende da barra de pinos/soquete. Tem que passar por cima do MAX17048 com os conectores JST |
| Códigos LCSC que faltam: F1, C1, D7, D8 | ⏳ |
| Rotação das peças no arquivo de montagem (CPL) | ⏳ a JLCPCB mostra uma prévia e às vezes pede girar alguma peça |
| Caixa | Depois: o encaixe na Makita vem da OBI Housing, a parte de cima é nossa, com furos para o giratório, BACK e CONFIRM |

## 🏭 Arquivos para a JLCPCB (pasta `fabricacao/`)

| Arquivo | Para quê |
|---|---|
| `makita-obi-gerber.zip` | Fabricar a placa (Gerber + furos) |
| `makita-obi-bom.csv` | Lista de peças SMD com o código LCSC |
| `makita-obi-cpl.csv` | Posição e rotação de cada peça |

Os módulos e os fios ficam fora da montagem da fábrica: você solda.

## 📐 Esquema elétrico

<img src="esquema-v1.png" width="100%">

Esquema completo em PDF: [makita-obi-esquema.pdf](makita-obi-esquema.pdf).

## 🗂️ Arquivos

| Arquivo | O que é |
|---|---|
| `makita-obi.kicad_pro` | Projeto do KiCad 10 (abra este) |
| `makita-obi.kicad_sch` / `.kicad_pcb` | Esquema e placa |
| `MakitaOBI.pretty/` | Pontos de solda dos módulos, da tela e dos fios |
| `MakitaOBI.3dshapes/` | Modelos 3D simples dos módulos, da tela e da bateria |
| `tools/pecas_v1.py` | **Lista de peças e ligações.** Mudou uma ligação? Edite aqui |
| `tools/layout_v1.py` | **Posição de cada peça** e textos da serigrafia |
| `tools/gerar_footprints.py` | Medidas dos módulos (pontos de solda e 3D) |
| `tools/gerar_esquema.py` · `gerar_placa.py` · `render_3d.py` · `exportar_jlc.py` | Geram o esquema, a placa (com Freerouting), as imagens 3D e os arquivos da JLCPCB |

Gerar tudo de novo (dentro de `hardware\tools`):

```powershell
python gerar_footprints.py
```

```powershell
python gerar_esquema.py ..\makita-obi.kicad_sch
```

```powershell
& "$env:LOCALAPPDATA\Programs\KiCad\10.0\bin\python.exe" gerar_placa.py tudo
```

```powershell
& "$env:LOCALAPPDATA\Programs\KiCad\10.0\bin\python.exe" render_3d.py
```

```powershell
python exportar_jlc.py
```

O `gerar_placa.py tudo` precisa do Java 21 e do `freerouting-2.1.0.jar` em `tools\freerouting\` (fica fora do Git).

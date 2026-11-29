# Makita OBI: o que separar na mesa

Tudo que vai ser usado no primeiro protótipo, na protoboard. O resto pode guardar.

Atualizado em 29/11/2026.

## ✅ Separar na mesa

| Foto | Componente | Qtd | Para quê |
|---|---|---|---|
### Placas e componentes (fotos tiradas por você)

| Foto | Componente | Qtd | Para quê |
|---|---|---|---|
| <img src="fotos/esp32-c3.jpg" width="160"> | **ESP32-C3 SuperMini (HW-466B)** | 1 (guarde as outras 5) | O "cérebro" do aparelho |
| <img src="fotos/oled-recorte.jpg" width="160"> | **Módulo OLED 1,3" com botão giratório, BACK e CONFIRM** | 1 | Tela e controles |
| <img src="fotos/conector-makita.jpg" width="160"> | **Conector Makita** (ponta laranja com cabo amarelo) | 1 | Encaixa na bateria Makita |
| <img src="fotos/buzzer.jpg" width="160"> | **Buzzer** (redondo preto, fios vermelho e preto) | 1 | Bipe ao ler e destravar. Opcional |
| <img src="fotos/led-bicolor.jpg" width="160"> | **LED bicolor de 3 pernas** (fios vermelho, preto e verde) | 1 | Luz de status: bateria boa ou bloqueada |
| <img src="fotos/resistor-4k7.jpg" width="160"> | **Resistor 4K7** (gaveta "4K7") | 2 | DATA e ENABLE da Makita |
| <img src="fotos/resistor-330r.jpg" width="160"> | **Resistor 330R** (gaveta "330R") | 2 | Um para cada cor do LED |
| <img src="fotos/resistor-100r.jpg" width="160"> | **Resistor 100R** (gaveta "100R") | 1 | Protege o pino da C3 que liga o buzzer |
| <img src="fotos/resistor-100k.jpg" width="160"> | **Resistor 100K** (gaveta "100K") | 1 | Medir a tensão da bateria |
| <img src="fotos/resistor-10k.jpg" width="160"> | **Resistor 10K** (gaveta "10K") | 1 | Medir a tensão da bateria |
| <img src="fotos/mp1584.jpg" width="160"> | **Step-down MP1584EN** (verde, pequeno, escrito MP1584EN no chip) | 1 | Transforma os 18 V da Makita em 5 V |
| <img src="fotos/tp4056-protecao.jpg" width="160"> | **Carregador TP4056 com proteção** (azul, micro USB, escrito B+ B- OUT+ OUT-) | 1 | Carrega e protege a bateria interna |
| <img src="fotos/bateria-bak-900mah.jpg" width="160"> | **Bateria BAK 900 mAh** (azul e prata, com fios) | 1 | Bateria interna. A melhor para a caixa |
| <img src="fotos/bateria-vape.jpg" width="160"> | **Célula pequena de vape** (com fio vermelho e preto) | 1 | Reserva, caso a BAK não sirva |

### Bancada

> As fotos desta tabela são de anúncios de lojas e ficam só na pasta local `privado/` (não vão para o repositório público).

| Foto | Componente | Qtd | Para quê |
|---|---|---|---|
| <img src="fotos/mb102-jumpers.jpg" width="160"> | **Protoboard MB-102 + módulo de energia + jumpers flexíveis** (compra de 2021) | 1 kit | Montar sem solda. Os jumpers flexíveis ligam a C3 na tela |
| <img src="fotos/jumpers-rigidos.jpg" width="160"> | **Caixa de jumpers rígidos** (560 peças, compra de 2025) | alguns | Ligações curtas na protoboard |
| <img src="fotos/jumpers-24awg.jpg" width="160"> | **Jumpers 24 AWG estanhados** (compra de 2025) | alguns | Reserva de fios |
| <img src="fotos/cabo-usbc.jpg" width="160"> | **Cabo USB-C de dados** (Essager, C dos dois lados) | 1 | Gravar o programa na C3. Se o PC não tiver entrada USB-C, use um cabo USB-A → USB-C de **dados** |
| <img src="fotos/multimetro.png" width="160"> | **Multímetro GVDA** | 1 | Ajustar o MP1584 para 5 V e medir as baterias |
| <img src="fotos/ferro-hs02.jpg" width="160"> | **Estação de solda FNIRSI HS-02** + estanho | 1 | Soldar os pinos da C3, se vieram soltos |
| <img src="fotos/fio-30awg.jpg" width="160"> | **Fio 30 AWG, 8 cores** (rolo de 250 m) | um pedaço | Ligações finais soldadas |

## 🛒 Ainda falta comprar (não precisa para começar)

| Componente | Qtd | Para quê |
|---|---|---|
| Diodo Schottky **1N5819** | 2 | Juntar as duas fontes de energia (Makita e bateria interna) |
| Diodo zener **3,3 V** | 2 | Proteger a medição de tensão |
| Chave liga/desliga mini (SS12D00) | 1 | Desligar a bateria interna |
| Termo-retrátil fino (1 a 2 mm) | 1 kit | Isolar as emendas |
| Terminais espada fêmea pequenos | 1 pacote | Ligar os fios no conector Makita, se o cabo não servir |

> Dá para começar sem isso: no primeiro teste a C3 fica ligada só no USB do PC.

## 📦 Pode guardar

| Foto | Componente | Por que não entra |
|---|---|---|
| <img src="fotos/guardar-lm2596.jpg" width="120"> | Step-down LM2596 | Faz o mesmo que o MP1584, mas é bem maior |
| <img src="fotos/guardar-mt3608.jpg" width="120"> | Step-up MT3608 | A C3 funciona direto com a bateria, sem step-up |
| <img src="fotos/guardar-xl6009.jpg" width="120"> | Step-up XL6009 | Idem |
| <img src="fotos/guardar-j5019.jpg" width="120"> | Carregador + step-up J5019 | Não tem proteção da bateria |
| <img src="fotos/guardar-usb-pd.jpg" width="120"> | Gatilho USB-C PD (9/12/15/20 V) | Não tem uso neste projeto |
| — | ESP32-C6, ESP32 DevKitC, NodeMCU, Pro Micro | A placa do projeto é a C3 |
| — | Arduino UNO | Só se quiser testar o OBI original pelo PC. Pode guardar |
| — | Pilhas Fanso (ER26500H e CR123A) | **Não são recarregáveis.** Nunca no carregador |
| — | Baterias amassadas ou sujas (ATL, a da placa verde, Samsung com marcas) | **Danificadas.** Separe para reciclagem, longe das outras |
| — | Demais baterias de celular e tablet | Grandes demais para a caixa |

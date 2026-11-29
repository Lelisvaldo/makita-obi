# Makita OBI: tarefas na protoboard

Uma etapa por vez. Ao terminar cada uma, me conte o resultado: eu atualizo o firmware e passamos para a próxima.

**Nomes usados aqui:** **Makita** = bateria da ferramenta · **bateria interna** = BAK 900 mAh · **BACK** = botão de voltar (escrito "BAK" na placa da tela).

> ⚠️ Não segure nenhum botão **na hora de ligar** a C3.

## 🛒 Comprar

- [ ] **Módulo MAX17048** (preto, "MAX17048, 1pc"; 2 se quiser reserva). **Não** é o MAX31865.
- [ ] Diodos **1N5819** (2), se ainda não chegaram.

## 1️⃣ Testar a versão 0.2.0 (já gravada)

Roteiro completo no fim do [COMO-USAR.md](COMO-USAR.md).

- [ ] Ligar: aparece a barra de carga e depois a tela inicial.
- [ ] Tirar e pôr a Makita: "Encaixe a bateria", um bipe e o LED verde.
- [ ] Girar na tela inicial: Células › Temperaturas › Saúde › Detalhes.
- [ ] Apertar o giratório: abre o menu. BACK volta.
- [ ] CONFIRM na tela inicial: lê a Makita na hora.
- [ ] Sobre › Teste: cada botão mostra "ON", o LED troca de cor e o bipe toca.
- [ ] Configurações › Estilo menu: testar o carrossel.
- [ ] Ferramentas › Backup › Salvar agora (com o Wi-Fi desligado também).
- [ ] Celular na rede `Makita-OBI` (senha `12345678`), abrir http://192.168.4.1 e ver o Debug com a tela ao vivo.
- [ ] Anotar o que não funcionou ou ficou estranho.

## 2️⃣ Medir os fios da bateria interna

Multímetro, sem ligar em nada.

| Medição | Escala | Esperado |
|---|---|---|
| 🔴 Vermelho 1 × ⚫ preto | Tensão contínua (V) | 3,6 a 4,2 V |
| 🔴 Vermelho 2 × ⚫ preto | Tensão contínua (V) | 3,6 a 4,2 V |
| 🔴 Vermelho 1 × 🔴 vermelho 2 | Continuidade | Bipa (são o mesmo +) |
| 🟡 Amarelo × ⚫ preto | Resistência (Ω) | Perto de 10 kΩ = sensor de temperatura |

- [ ] Anotar os valores.
- [ ] Isolar a ponta do 🟡 amarelo com fita ou termorretrátil.

## 3️⃣ Bateria interna no carregador

| Fio | Vai em |
|---|---|
| 🔴 Os dois vermelhos, juntos | **B+** do TP4056 |
| ⚫ Preto | **B−** do TP4056 |

- [ ] Ligar o micro USB do TP4056 no carregador: LED vermelho = carregando, azul/verde = cheia.
- [ ] Medir **OUT+ × OUT−**: deve dar a mesma tensão da bateria.
- [ ] Ainda **não** ligar o OUT+ na C3.

## 4️⃣ Step-down (MP1584) ajustado

- [ ] Ligar a Makita só na **entrada** do MP1584 (+ grande no IN+, − grande no IN−).
- [ ] Girar o trimpot até a saída dar **5,0 V** no multímetro.
- [ ] Ainda **não** ligar a saída na C3.

## 5️⃣ Juntar as duas fontes (quando os diodos chegarem)

Faço o desenho da ligação antes desta etapa.

- [ ] Saída do MP1584 → diodo 1N5819 → pino **5V** da C3.
- [ ] OUT+ do TP4056 → chave liga/desliga → diodo 1N5819 → pino **5V** da C3.
- [ ] Todos os − juntos no **G** da C3.
- [ ] Testar sem o USB do PC: com a Makita, com a bateria interna e com as duas.

## 6️⃣ Medidor da bateria interna (quando o MAX17048 chegar)

| No módulo | Vai em |
|---|---|
| VIN | 3V3 da C3 |
| GND | trilho − |
| SDA | fileira do SDA da tela (GPIO5) |
| SCL | fileira do SCL da tela (GPIO6) |
| JST − + | bateria interna (vermelho no +, preto no −) |

- [ ] Me avisar: eu gravo o firmware com o ícone da bateria na tela e no site.

## 7️⃣ Depois

- [ ] Destravar e zerar, sempre com backup antes, numa Makita de teste.
- [ ] Quando tudo estiver aprovado: placa própria montada pela fábrica.

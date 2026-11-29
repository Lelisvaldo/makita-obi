# Ligação 2: bateria Makita na C3

✅ **Funcionando** desde 29/11/2026. A C3 leu a BL1830B: 19,27 V, 36 cargas, 3,0 Ah, sem trava.

<img src="fotos/ligacao-2-bateria.png" width="100%">

## 🗺️ Mapa

| Peça | Fio | Jumper | Vai em |
|---|---|---|---|
| **Conector laranja** | **fio 2** (DATA) | 🟠 laranja | fileira do **pino 3** da C3 |
| **Conector laranja** | **fio 6** (ENABLE) | ⚪ branco | fileira do **pino 4** da C3 |
| **Resistor 4K7** nº 1 | — | — | fileira do **jumper laranja** → trilho **+** |
| **Resistor 4K7** nº 2 | — | — | fileira do **jumper branco** → trilho **+** |
| **Garra jacaré** | — | ⚫ preto | **−** grande da bateria → trilho **−** |
| **Conector laranja** | fios 1, 3, 4 e 5 | — | não usa, só isola as pontas |

> O **+** grande da bateria não liga agora. Ele entra depois, com o MP1584 e os diodos, e nunca vai direto na C3.

## 📟 O que o aparelho faz

A C3 lê a bateria sozinha **a cada 3 segundos**.

| Controle | Função |
|---|---|
| **Girar** | Troca de página (1: resumo, 2: células, 3: datas, temperaturas e erro) |
| **CONFIRM** ou **apertar o giratório** | Lê de novo na hora, com bipe |
| **LED verde** | Bateria OK |
| **LED vermelho** + 2 bipes graves | Travada ou com erro |
| LED apagado e "Encaixe a bateria" | Sem bateria |

**Pelo Wi-Fi (celular ou PC):**
- Rede **OpenBatteryInfo**, senha `12345678`.
- Página: **http://192.168.4.1**.

## 🔧 O que foi corrigido no firmware (`firmware-obi-esp32`)

| Problema | Correção |
|---|---|
| Só tentava entrar numa rede de casa | Cria a rede própria **OpenBatteryInfo**, sem rota de internet (o celular e o PC continuam com internet) |
| Nunca ouvia a bateria | O pino DATA não era configurado como entrada digital na partida |
| Capacidade errada (23,2 Ah) | Lia o byte 18; o certo é o 16 (3,0 Ah) |
| Leitura com lixo de vez em quando (2049 cargas) | Lê duas vezes e só aceita se as duas forem iguais |
| — | Tela OLED, LED, buzzer e botões (`src/tela.h`) |
| — | Teste da linha em `/api/diag` (tensão no DATA e resposta da bateria) |

## ⌨️ Gravar de novo

```powershell
cd firmware-obi-esp32
```

```powershell
pio run -e esp32c3_web -t upload --upload-port COM3
```

// Teste de hardware do leitor Makita (ESP32-C3 SuperMini HW-466B)
// Mostra na tela o estado dos botões e do giratório, troca a cor do LED
// e bipa no buzzer. Pinos conforme PLANO-DO-APARELHO.md.

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

// Tela
constexpr int PIN_SDA = 5;
constexpr int PIN_SCL = 6;
// Botões e giratório (ativos em nível baixo)
constexpr int PIN_PSH = 8;   // apertar o giratório
constexpr int PIN_BAK = 2;   // BACK
constexpr int PIN_CON = 9;   // CONFIRM
constexpr int PIN_TRA = 20;  // giratório A
constexpr int PIN_TRB = 21;  // giratório B
// LED bicolor (cátodo comum no GND) e buzzer
constexpr int PIN_LED1 = 7;
constexpr int PIN_LED2 = 10;
constexpr int PIN_BUZ = 0;

U8G2_SH1106_128X64_NONAME_F_HW_I2C tela(U8G2_R0, U8X8_PIN_NONE);

volatile int contador = 0;
volatile uint8_t ultimoEstado = 0;

void IRAM_ATTR lerGiratorio() {
  // Decodificação simples de quadratura
  uint8_t estado = (digitalRead(PIN_TRA) << 1) | digitalRead(PIN_TRB);
  static const int8_t tabela[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  contador += tabela[(ultimoEstado << 2) | estado];
  ultimoEstado = estado;
}

void bipe(int freq, int ms) {
  tone(PIN_BUZ, freq, ms);
}

// modo 0 = apagado, 1 = cor 1, 2 = cor 2, 3 = as duas
void ledModo(int modo) {
  digitalWrite(PIN_LED1, (modo == 1 || modo == 3) ? HIGH : LOW);
  digitalWrite(PIN_LED2, (modo == 2 || modo == 3) ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_PSH, INPUT_PULLUP);
  pinMode(PIN_BAK, INPUT_PULLUP);
  pinMode(PIN_CON, INPUT_PULLUP);
  pinMode(PIN_TRA, INPUT_PULLUP);
  pinMode(PIN_TRB, INPUT_PULLUP);
  pinMode(PIN_LED1, OUTPUT);
  pinMode(PIN_LED2, OUTPUT);
  pinMode(PIN_BUZ, OUTPUT);

  ultimoEstado = (digitalRead(PIN_TRA) << 1) | digitalRead(PIN_TRB);
  attachInterrupt(PIN_TRA, lerGiratorio, CHANGE);
  attachInterrupt(PIN_TRB, lerGiratorio, CHANGE);

  Wire.begin(PIN_SDA, PIN_SCL);
  tela.begin();

  // Sequência de partida: cor 1, cor 2, as duas, e um bipe
  for (int m = 1; m <= 3; m++) {
    ledModo(m);
    delay(400);
  }
  ledModo(0);
  bipe(2000, 120);
  Serial.println("Teste de hardware iniciado");
}

void loop() {
  int giro;
  noInterrupts();
  giro = contador / 4;  // a maioria dos EC11 dá 4 passos por clique
  interrupts();

  bool psh = digitalRead(PIN_PSH) == LOW;
  bool bak = digitalRead(PIN_BAK) == LOW;
  bool con = digitalRead(PIN_CON) == LOW;

  // O giratório escolhe a cor do LED
  int modo = ((giro % 4) + 4) % 4;
  ledModo(modo);

  // Cada botão bipa num tom diferente
  static bool antPsh = false, antBak = false, antCon = false;
  if (psh && !antPsh) bipe(1500, 80);
  if (bak && !antBak) bipe(1000, 80);
  if (con && !antCon) bipe(2500, 80);
  antPsh = psh; antBak = bak; antCon = con;

  static const char *nomes[] = {"apagado", "cor 1 (pino 7)", "cor 2 (pino 10)", "as duas"};

  tela.clearBuffer();
  tela.setFont(u8g2_font_6x12_tf);
  tela.drawStr(0, 10, "TESTE LEITOR MAKITA");
  tela.drawHLine(0, 13, 128);
  char linha[32];
  snprintf(linha, sizeof(linha), "Giratorio: %d", giro);
  tela.drawStr(0, 26, linha);
  snprintf(linha, sizeof(linha), "LED: %s", nomes[modo]);
  tela.drawStr(0, 38, linha);
  snprintf(linha, sizeof(linha), "PSH:%s BAK:%s", psh ? "ON " : "off", bak ? "ON " : "off");
  tela.drawStr(0, 50, linha);
  snprintf(linha, sizeof(linha), "CON:%s", con ? "ON " : "off");
  tela.drawStr(0, 62, linha);
  tela.sendBuffer();

  delay(20);
}

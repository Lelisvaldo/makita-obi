#include <Arduino.h>

// Testa as duas combinações: (data=3, en=4) e invertido (data=4, en=3)
static int presence(int data) {
  pinMode(data, INPUT);
  delayMicroseconds(50);
  if (!digitalRead(data)) return -1;          // linha presa em LOW
  digitalWrite(data, LOW);
  pinMode(data, OUTPUT);
  delayMicroseconds(750);
  pinMode(data, INPUT);
  delayMicroseconds(70);
  int r = !digitalRead(data);
  delayMicroseconds(410);
  return r;
}

static void teste(int data, int en) {
  pinMode(data, INPUT); pinMode(en, INPUT);
  delay(50);
  int mvD0 = analogReadMilliVolts(data), mvE0 = analogReadMilliVolts(en);
  pinMode(en, OUTPUT); digitalWrite(en, HIGH);
  delay(400);
  pinMode(data, INPUT);
  int mvD1 = analogReadMilliVolts(data);
  int p = presence(data);
  pinMode(data, INPUT);
  digitalWrite(en, LOW); pinMode(en, INPUT);
  Serial.printf("DATA=GPIO%d EN=GPIO%d | repouso: DATA %4d mV, EN %4d mV | EN ligado: DATA %4d mV | resposta da bateria: %s\n",
    data, en, mvD0, mvE0, mvD1, p == 1 ? "SIM" : (p == 0 ? "nao" : "linha presa em 0 V"));
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("Diagnostico Makita pronto");
}

void loop() {
  teste(3, 4);
  delay(300);
  teste(4, 3);
  Serial.println("---");
  delay(2000);
}

#include <Arduino.h>

const int LED_660 = 4;
const int LED_730 = 5;
const int LED_850 = 6;
const int LED_940 = 7;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_660, OUTPUT);
  pinMode(LED_730, OUTPUT);
  pinMode(LED_850, OUTPUT);
  pinMode(LED_940, OUTPUT);

  digitalWrite(LED_660, LOW);
  digitalWrite(LED_730, LOW);
  digitalWrite(LED_850, LOW);
  digitalWrite(LED_940, LOW);

  Serial.println("ESTACION PPG");
  Serial.println("Prueba de GPIO iniciada");
}

void loop() {
  Serial.println("Activando LED 660 nm");
  digitalWrite(LED_660, HIGH);
  delay(1000);
  digitalWrite(LED_660, LOW);

  Serial.println("Activando LED 730 nm");
  digitalWrite(LED_730, HIGH);
  delay(1000);
  digitalWrite(LED_730, LOW);

  Serial.println("Activando LED 850 nm");
  digitalWrite(LED_850, HIGH);
  delay(1000);
  digitalWrite(LED_850, LOW);

  Serial.println("Activando LED 940 nm");
  digitalWrite(LED_940, HIGH);
  delay(1000);
  digitalWrite(LED_940, LOW);

  Serial.println("Ciclo terminado");
  Serial.println("--------------------");
  delay(1000);
}

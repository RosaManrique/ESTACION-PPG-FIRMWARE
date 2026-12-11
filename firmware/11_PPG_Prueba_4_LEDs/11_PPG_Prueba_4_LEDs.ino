#include <Arduino.h>

const uint8_t LED_PINS[4] = {4, 5, 6, 7};
const char* LED_NAMES[4] = {
  "LED 660 nm",
  "LED 730 nm",
  "LED 850 nm",
  "LED 940 nm"
};

const unsigned long TIME_ON = 3000;
const unsigned long TIME_OFF = 1000;

void apagarTodos() {
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], LOW);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("==============================");
  Serial.println("ESTACION PPG MULTIESPECTRAL");
  Serial.println("PRUEBA DE LOS CUATRO LED");
  Serial.println("==============================");

  for (int i = 0; i < 4; i++) pinMode(LED_PINS[i], OUTPUT);
  apagarTodos();
  Serial.println("Inicializacion completada");
  Serial.println("Iniciando secuencia...");
}

void loop() {
  for (int i = 0; i < 4; i++) {
    apagarTodos();
    Serial.println("------------------------------");
    Serial.print("ACTIVANDO: ");
    Serial.println(LED_NAMES[i]);
    digitalWrite(LED_PINS[i], HIGH);
    delay(TIME_ON);
    digitalWrite(LED_PINS[i], LOW);
    Serial.print("APAGANDO: ");
    Serial.println(LED_NAMES[i]);
    delay(TIME_OFF);
  }

  apagarTodos();
  Serial.println("==============================");
  Serial.println("CICLO COMPLETADO");
  Serial.println("Reiniciando secuencia...");
  Serial.println("==============================");
  delay(2000);
}

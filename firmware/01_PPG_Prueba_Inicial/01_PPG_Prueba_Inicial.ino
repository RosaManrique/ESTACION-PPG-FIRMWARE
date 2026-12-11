#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("================================");
  Serial.println("ESTACION PPG MULTIESPECTRAL");
  Serial.println("ESP32-S3 INICIALIZADO");
  Serial.println("Firmware: prueba inicial");
  Serial.println("================================");
}

void loop() {
  Serial.print("Sistema funcionando. Tiempo: ");
  Serial.print(millis());
  Serial.println(" ms");
  delay(1000);
}

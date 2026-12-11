#include <HX711.h>

#define HX711_DOUT 15
#define HX711_SCK  16

HX711 balanza;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("PRUEBA DEL HX711");
  balanza.begin(HX711_DOUT, HX711_SCK);
  Serial.println("Inicializando HX711...");
}

void loop() {
  if (balanza.is_ready()) {
    long lectura = balanza.read_average(10);
    Serial.print("HX711 RAW: ");
    Serial.println(lectura);
  } else {
    Serial.println("HX711 no esta listo. Revisar conexiones.");
  }
  delay(500);
}

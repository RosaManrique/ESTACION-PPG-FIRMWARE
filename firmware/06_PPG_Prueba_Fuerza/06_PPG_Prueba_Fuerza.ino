#include <HX711.h>

#define HX711_DOUT 15
#define HX711_SCK 16

HX711 balanza;
long valorCero = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("ESTACION PPG");
  Serial.println("PRUEBA DE CELDA DE CARGA");
  balanza.begin(HX711_DOUT, HX711_SCK);

  Serial.println("Esperando HX711...");
  unsigned long inicio = millis();

  while (!balanza.is_ready()) {
    if (millis() - inicio > 5000) {
      Serial.println("ERROR: HX711 no responde");
      while (true) delay(1000);
    }
    delay(50);
  }

  Serial.println("HX711 conectado correctamente");
  Serial.println("Registrando cero...");
  valorCero = balanza.read_average(30);
  Serial.print("VALOR BASE: ");
  Serial.println(valorCero);
  Serial.println("Coloca una carga conocida");
}

void loop() {
  if (balanza.is_ready()) {
    long lectura = balanza.read_average(10);
    long diferencia = lectura - valorCero;

    Serial.print("RAW: ");
    Serial.print(lectura);
    Serial.print(" | DELTA: ");
    Serial.println(diferencia);
  } else {
    Serial.println("Esperando lectura...");
  }
  delay(500);
}

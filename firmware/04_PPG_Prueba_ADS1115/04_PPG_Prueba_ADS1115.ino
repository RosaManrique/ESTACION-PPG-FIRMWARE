#include <Wire.h>
#include <Adafruit_ADS1X15.h>

#define SDA_PIN 8
#define SCL_PIN 9

Adafruit_ADS1115 ads;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("PRUEBA DEL ADS1115");

  Wire.begin(SDA_PIN, SCL_PIN, 100000);

  if (!ads.begin(0x48, &Wire)) {
    Serial.println("ERROR: No se pudo iniciar el ADS1115");
    while (1) delay(1000);
  }

  ads.setGain(GAIN_ONE);
  ads.setDataRate(RATE_ADS1115_128SPS);
  Serial.println("ADS1115 iniciado correctamente");
}

void loop() {
  int16_t lecturaPPG = ads.readADC_Differential_0_1();
  float voltajePPG = ads.computeVolts(lecturaPPG);

  int16_t lecturaA2 = ads.readADC_SingleEnded(2);
  float voltajeA2 = ads.computeVolts(lecturaA2);

  Serial.println("-------------------------");
  Serial.print("PPG A0-A1 | Valor: ");
  Serial.print(lecturaPPG);
  Serial.print(" | Voltaje: ");
  Serial.print(voltajePPG, 4);
  Serial.println(" V");

  Serial.print("Canal A2  | Valor: ");
  Serial.print(lecturaA2);
  Serial.print(" | Voltaje: ");
  Serial.print(voltajeA2, 4);
  Serial.println(" V");

  delay(1000);
}

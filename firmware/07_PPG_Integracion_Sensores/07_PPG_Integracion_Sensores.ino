#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include "HX711.h"

#define SDA_PIN 8
#define SCL_PIN 9
#define HX_DOUT 15
#define HX_SCK 16

Adafruit_ADS1115 ads;
HX711 balanza;
bool adsOK = false;

const unsigned long INTERVALO = 500;
unsigned long tiempoAnterior = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("================================");
  Serial.println("ESTACION PPG MULTIESPECTRAL");
  Serial.println("INTEGRACION DE SENSORES");
  Serial.println("================================");

  Wire.begin(SDA_PIN, SCL_PIN, 100000);

  if (ads.begin(0x48, &Wire)) {
    adsOK = true;
    ads.setGain(GAIN_ONE);
    ads.setDataRate(RATE_ADS1115_128SPS);
    Serial.println("[OK] ADS1115 conectado");
  } else {
    Serial.println("[ERROR] ADS1115 no detectado");
  }

  balanza.begin(HX_DOUT, HX_SCK);
  if (balanza.wait_ready_timeout(1000)) {
    Serial.println("[OK] HX711 conectado");
  } else {
    Serial.println("[AVISO] HX711 no listo al iniciar");
  }

  Serial.println("--------------------------------");
  Serial.println("Tiempo_ms,PPG_RAW,PPG_V,NTC_RAW,NTC_V,HX711_RAW");
}

void loop() {
  unsigned long tiempoActual = millis();

  if (tiempoActual - tiempoAnterior >= INTERVALO) {
    tiempoAnterior = tiempoActual;

    int16_t ppgRaw = 0;
    int16_t ntcRaw = 0;
    float ppgVoltaje = 0;
    float ntcVoltaje = 0;

    if (adsOK) {
      ppgRaw = ads.readADC_Differential_0_1();
      ntcRaw = ads.readADC_SingleEnded(2);
      ppgVoltaje = ads.computeVolts(ppgRaw);
      ntcVoltaje = ads.computeVolts(ntcRaw);
    }

    bool hxOK = balanza.is_ready();
    long hxRaw = 0;
    if (hxOK) hxRaw = balanza.read();

    Serial.print(tiempoActual);
    Serial.print(",");

    if (adsOK) {
      Serial.print(ppgRaw);
      Serial.print(",");
      Serial.print(ppgVoltaje, 5);
      Serial.print(",");
      Serial.print(ntcRaw);
      Serial.print(",");
      Serial.print(ntcVoltaje, 5);
    } else {
      Serial.print("NA,NA,NA,NA");
    }

    Serial.print(",");
    if (hxOK) Serial.println(hxRaw);
    else Serial.println("NOT_READY");
  }
}

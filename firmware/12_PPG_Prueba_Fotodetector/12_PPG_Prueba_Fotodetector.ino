#include <Wire.h>
#include <Adafruit_ADS1X15.h>

Adafruit_ADS1115 ads;
#define SDA_PIN 8
#define SCL_PIN 9

const int LED_PINS[4] = {4, 5, 6, 7};
const char* STATES[5] = {"DARK", "CH660", "CH730", "CH850", "CH940"};
const int WAVELENGTHS[5] = {0, 660, 730, 850, 940};
const int SAMPLES = 15;
const unsigned long SETTLE_MS = 300;
const unsigned long SAMPLE_INTERVAL_MS = 50;

void allLedsOff() {
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], LOW);
}

void measureChannel(int index) {
  allLedsOff();
  if (index > 0) digitalWrite(LED_PINS[index - 1], HIGH);
  delay(SETTLE_MS);

  Serial.println();
  Serial.print("# Estado: ");
  Serial.println(STATES[index]);

  for (int i = 0; i < SAMPLES; i++) {
    int16_t a0Raw = ads.readADC_SingleEnded(0);
    int16_t a1Raw = ads.readADC_SingleEnded(1);
    int16_t ppgRaw = ads.readADC_Differential_0_1();

    float a0Volts = ads.computeVolts(a0Raw);
    float a1Volts = ads.computeVolts(a1Raw);
    float ppgVolts = ads.computeVolts(ppgRaw);

    Serial.print(millis());
    Serial.print(",");
    Serial.print(STATES[index]);
    Serial.print(",");
    Serial.print(WAVELENGTHS[index]);
    Serial.print(",");
    Serial.print(a0Raw);
    Serial.print(",");
    Serial.print(a0Volts, 6);
    Serial.print(",");
    Serial.print(a1Raw);
    Serial.print(",");
    Serial.print(a1Volts, 6);
    Serial.print(",");
    Serial.print(ppgRaw);
    Serial.print(",");
    Serial.println(ppgVolts, 6);

    delay(SAMPLE_INTERVAL_MS);
  }
  allLedsOff();
}

void runOpticalTest() {
  Serial.println();
  Serial.println("===== INICIO PRUEBA OPTICA =====");
  for (int state = 0; state < 5; state++) measureChannel(state);
  allLedsOff();
  Serial.println();
  Serial.println("===== FIN PRUEBA OPTICA =====");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  for (int i = 0; i < 4; i++) pinMode(LED_PINS[i], OUTPUT);
  allLedsOff();

  Wire.begin(SDA_PIN, SCL_PIN, 100000);
  if (!ads.begin(0x48, &Wire)) {
    Serial.println("ERROR: ADS1115 no detectado");
    while (true) delay(1000);
  }

  ads.setGain(GAIN_ONE);
  ads.setDataRate(RATE_ADS1115_475SPS);
  Serial.println("ESTACION PPG");
  Serial.println("FOTODETECTOR BPW34");
  Serial.println("ADS1115 INICIADO");
  Serial.println("Tiempo,Estado,NM,A0_RAW,A0_V,A1_RAW,A1_V,PPG_RAW,PPG_V");
  Serial.println("Enviar T para iniciar prueba optica.");
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();
    if (command == 'T' || command == 't') runOpticalTest();
  }
}

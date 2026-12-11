#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include "HX711.h"

const int LED_PINS[4] = {4, 5, 6, 7};
const int WAVELENGTHS[4] = {660, 730, 850, 940};
#define SDA_PIN 8
#define SCL_PIN 9
#define HX_DOUT 15
#define HX_SCK 16

Adafruit_ADS1115 ads;
HX711 balanza;
bool adsOK = false;

enum State { DARK, CH660, CH730, CH850, CH940, AUX };
State currentState = DARK;

const unsigned long STATE_TIME = 500;
const unsigned long SETTLE_TIME = 50;
unsigned long stateStart = 0;
bool sampleTaken = false;

void allLedsOff() {
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], LOW);
}

const char* stateName(State state) {
  switch (state) {
    case DARK: return "DARK";
    case CH660: return "CH660";
    case CH730: return "CH730";
    case CH850: return "CH850";
    case CH940: return "CH940";
    case AUX: return "AUX";
  }
  return "UNKNOWN";
}

int getWavelength(State state) {
  switch (state) {
    case CH660: return 660;
    case CH730: return 730;
    case CH850: return 850;
    case CH940: return 940;
    default: return 0;
  }
}

void activateLed(State state) {
  allLedsOff();
  if (state >= CH660 && state <= CH940) {
    int index = state - CH660;
    digitalWrite(LED_PINS[index], HIGH);
  }
}

State nextState(State state) {
  switch (state) {
    case DARK: return CH660;
    case CH660: return CH730;
    case CH730: return CH850;
    case CH850: return CH940;
    case CH940: return AUX;
    case AUX: return DARK;
  }
  return DARK;
}

void changeState(State newState) {
  currentState = newState;
  stateStart = millis();
  sampleTaken = false;
  activateLed(currentState);
  Serial.print("Estado: ");
  Serial.println(stateName(currentState));
}

void readPPG() {
  int raw = ads.readADC_Differential_0_1();
  float voltage = ads.computeVolts(raw);

  Serial.print(millis());
  Serial.print(",");
  Serial.print(stateName(currentState));
  Serial.print(",");
  Serial.print(getWavelength(currentState));
  Serial.print(",");
  Serial.print(raw);
  Serial.print(",");
  Serial.print(voltage, 6);
  Serial.println(",,,");
}

void readAux() {
  int ntcRaw = ads.readADC_SingleEnded(2);
  float ntcVoltage = ads.computeVolts(ntcRaw);

  Serial.print(millis());
  Serial.print(",AUX,0,,,");
  Serial.print(ntcRaw);
  Serial.print(",");
  Serial.print(ntcVoltage, 6);
  Serial.print(",");

  if (balanza.is_ready()) Serial.println(balanza.read());
  else Serial.println("NA");
}

void processState() {
  if (sampleTaken) return;
  if (millis() - stateStart < SETTLE_TIME) return;

  if (currentState == AUX) {
    readAux();
  } else if (adsOK) {
    readPPG();
  } else {
    Serial.println("ERROR: ADS1115 no disponible");
  }
  sampleTaken = true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  for (int i = 0; i < 4; i++) pinMode(LED_PINS[i], OUTPUT);
  allLedsOff();

  Wire.begin(SDA_PIN, SCL_PIN, 100000);
  adsOK = ads.begin(0x48, &Wire);

  if (adsOK) {
    ads.setGain(GAIN_ONE);
    ads.setDataRate(RATE_ADS1115_128SPS);
    Serial.println("[OK] ADS1115");
  } else {
    Serial.println("[ERROR] ADS1115");
  }

  balanza.begin(HX_DOUT, HX_SCK);
  if (balanza.wait_ready_timeout(1000)) Serial.println("[OK] HX711");
  else Serial.println("[AVISO] HX711 no listo");

  Serial.println("Tiempo_ms,Estado,Longitud_nm,PPG_RAW,PPG_V,NTC_RAW,NTC_V,HX711_RAW");
  changeState(DARK);
}

void loop() {
  processState();
  if (millis() - stateStart >= STATE_TIME) {
    changeState(nextState(currentState));
  }
}

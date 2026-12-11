#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_ADS1X15.h>
#include "HX711.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define SDA_PIN 8
#define SCL_PIN 9
const int LED_PINS[4] = {4, 5, 6, 7};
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

int16_t ppgRaw = 0;
int16_t ntcRaw = 0;
float ppgVoltage = 0.0;
float ntcVoltage = 0.0;
long hxRaw = 0;
bool ppgValid = false;
bool ntcValid = false;
bool hxValid = false;

const char* stateName(State state) {
  switch (state) {
    case DARK: return "DARK";
    case CH660: return "CH660";
    case CH730: return "CH730";
    case CH850: return "CH850";
    case CH940: return "CH940";
    case AUX: return "AUX";
    default: return "UNKNOWN";
  }
}

int wavelength(State state) {
  switch (state) {
    case CH660: return 660;
    case CH730: return 730;
    case CH850: return 850;
    case CH940: return 940;
    default: return 0;
  }
}

void allLedsOff() {
  for (int i = 0; i < 4; i++) digitalWrite(LED_PINS[i], LOW);
}

void activateLed(State state) {
  allLedsOff();
  if (state >= CH660 && state <= CH940) {
    int index = state - CH660;
    digitalWrite(LED_PINS[index], HIGH);
  }
}

void updateOLED() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESTACION PPG");
  display.println("----------------");
  display.print("Estado: ");
  display.println(stateName(currentState));

  if (wavelength(currentState) > 0) {
    display.print("Canal: ");
    display.print(wavelength(currentState));
    display.println(" nm");
  } else {
    display.println("Canal: OSCURO");
  }

  if (currentState == AUX) {
    if (ntcValid) {
      display.print("NTC: ");
      display.print(ntcRaw);
      display.println(" RAW");
    } else display.println("NTC: --");

    if (hxValid) {
      display.print("HX711: ");
      display.println(hxRaw);
    } else display.println("HX711: --");
  } else {
    if (ppgValid) {
      display.print("PPG: ");
      display.print(ppgRaw);
      display.println(" RAW");
      display.print("Volt: ");
      display.print(ppgVoltage, 5);
      display.println(" V");
    } else {
      display.println("PPG: --");
      display.println("Volt: --");
    }
  }

  display.println("----------------");
  display.print("ADS: ");
  display.println(adsOK ? "OK" : "ERROR");
  display.display();
}

void enterState(State next) {
  currentState = next;
  stateStart = millis();
  sampleTaken = false;
  ppgValid = false;
  ntcValid = false;
  hxValid = false;
  activateLed(currentState);
  Serial.print("Estado: ");
  Serial.println(stateName(currentState));
  updateOLED();
}

State nextState(State state) {
  switch (state) {
    case DARK: return CH660;
    case CH660: return CH730;
    case CH730: return CH850;
    case CH850: return CH940;
    case CH940: return AUX;
    case AUX: return DARK;
    default: return DARK;
  }
}

void readPPG() {
  ppgRaw = ads.readADC_Differential_0_1();
  ppgVoltage = ads.computeVolts(ppgRaw);
  ppgValid = true;
  Serial.print(millis());
  Serial.print(",");
  Serial.print(stateName(currentState));
  Serial.print(",");
  Serial.print(wavelength(currentState));
  Serial.print(",");
  Serial.print(ppgRaw);
  Serial.print(",");
  Serial.print(ppgVoltage, 6);
  Serial.println(",,,");
}

void readAUX() {
  ntcRaw = ads.readADC_SingleEnded(2);
  ntcVoltage = ads.computeVolts(ntcRaw);
  ntcValid = true;
  hxValid = balanza.is_ready();
  if (hxValid) hxRaw = balanza.read();

  Serial.print(millis());
  Serial.print(",AUX,0,,,");
  Serial.print(ntcRaw);
  Serial.print(",");
  Serial.print(ntcVoltage, 6);
  Serial.print(",");
  if (hxValid) Serial.println(hxRaw);
  else Serial.println("NA");
}

void processState() {
  if (sampleTaken) return;
  if (millis() - stateStart < SETTLE_TIME) return;
  if (currentState == AUX) {
    if (adsOK) readAUX();
  } else if (adsOK) {
    readPPG();
  }
  sampleTaken = true;
  updateOLED();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  for (int i = 0; i < 4; i++) pinMode(LED_PINS[i], OUTPUT);
  allLedsOff();
  Wire.begin(SDA_PIN, SCL_PIN, 100000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS, true, false)) {
    Serial.println("ERROR OLED");
    while (true) delay(1000);
  }
  Serial.println("[OK] OLED");

  adsOK = ads.begin(0x48, &Wire);
  if (adsOK) {
    ads.setGain(GAIN_ONE);
    ads.setDataRate(RATE_ADS1115_128SPS);
    Serial.println("[OK] ADS1115");
  }

  balanza.begin(HX_DOUT, HX_SCK);
  if (balanza.wait_ready_timeout(1000)) Serial.println("[OK] HX711");
  else Serial.println("[AVISO] HX711");

  Serial.println("Tiempo_ms,Estado,Longitud_nm,PPG_RAW,PPG_V,NTC_RAW,NTC_V,HX711_RAW");
  enterState(DARK);
}

void loop() {
  processState();
  if (millis() - stateStart >= STATE_TIME) {
    enterState(nextState(currentState));
  }
}

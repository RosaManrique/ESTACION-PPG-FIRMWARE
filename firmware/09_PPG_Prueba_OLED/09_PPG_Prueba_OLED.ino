#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SDA_PIN 8
#define SCL_PIN 9
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("INICIANDO PANTALLA OLED");

  Wire.begin(SDA_PIN, SCL_PIN, 100000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS, true, false)) {
    Serial.println("ERROR: OLED no encontrada");
    while (true) delay(1000);
  }

  Serial.println("OLED iniciada correctamente");
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESTACION PPG");
  display.println("----------------");
  display.setCursor(0, 20);
  display.println("ESP32-S3");
  display.println("OLED CONECTADA");
  display.println("I2C: 0x3C");
  display.display();
}

void loop() {
  static unsigned long contador = 0;
  display.fillRect(0, 52, 128, 12, SSD1306_BLACK);
  display.setCursor(0, 52);
  display.print("Tiempo: ");
  display.print(contador++);
  display.display();
  delay(1000);
}

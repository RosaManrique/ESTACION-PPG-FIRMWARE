# Dependencias del entorno Arduino

Instalar desde Arduino IDE → Library Manager:

| Biblioteca | Uso |
|---|---|
| Adafruit ADS1X15 | ADS1115 |
| Adafruit GFX Library | Funciones gráficas OLED |
| Adafruit SSD1306 | Pantalla OLED SSD1306 |
| HX711 (Bogdan Necula / bogde) | Conversor de celda de carga |

`Wire.h` y `Arduino.h` forman parte del core de Arduino-ESP32.

Seleccionar el paquete de placas ESP32 de Espressif Systems y configurar la placa según la variante física. Para las pruebas se utilizó `ESP32S3 Dev Module`; confirmar opciones de flash/PSRAM para la revisión N16R8 concreta.

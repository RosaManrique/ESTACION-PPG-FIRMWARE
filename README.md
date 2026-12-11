# Firmware – Estación PPG multiespectral

Repositorio de desarrollo del firmware para ESP32-S3-DevKitC-1 N16R8 de la estación PPG multiespectral.

## Alcance actual

Este repositorio contiene sketches de prueba e integración preliminar que se ejecutaron durante la puesta en marcha del hardware. No representa todavía el firmware final del proyecto.

### Pines usados en las pruebas

| Señal | Pin |
|---|---:|
| LED 660 nm | GPIO4 |
| LED 730 nm | GPIO5 |
| LED 850 nm | GPIO6 |
| LED 940 nm | GPIO7 |
| I2C SDA | GPIO8 |
| I2C SCL | GPIO9 |
| HX711 DOUT | GPIO15 |
| HX711 SCK | GPIO16 |

### Direcciones I2C observadas

- ADS1115: `0x48`
- OLED SSD1306: `0x3C`

**Incidencia abierta:** aunque anteriormente se detectaron ambos dispositivos, en una prueba posterior el escáner I2C informó `Total de dispositivos: 0`. Resolver esta incidencia antes de considerar estable la integración I2C.

## Estructura

Los sketches están separados en carpetas. Cada carpeta tiene un archivo `.ino` con el mismo nombre que la carpeta, como requiere Arduino IDE.

- `01`–`06`: pruebas individuales de comunicación y sensores.
- `07`–`10`: integración de sensores, estados y OLED.
- `11`: prueba secuencial de los cuatro emisores.
- `12`: prueba óptica del fotodetector.

Cada carpeta contiene un `README.md` con su objetivo, resultado conocido y limitaciones.

## Entorno de desarrollo

- Arduino IDE 2.x.
- Paquete de placas `esp32` de Espressif Systems.
- Placa seleccionada para las pruebas: `ESP32S3 Dev Module`.
- Monitor Serie: 115200 baudios.

## Bibliotecas

Instalar desde Library Manager de Arduino IDE:

1. Adafruit ADS1X15.
2. Adafruit GFX Library.
3. Adafruit SSD1306.
4. HX711 de Bogdan Necula / bogde.

`Wire` y `Arduino.h` forman parte del entorno Arduino-ESP32.

## Estado de validación

**Comprobado en las pruebas compartidas:** arranque y Serial, GPIO, encendido de emisores, lectura inicial ADS1115, lectura RAW HX711, OLED, secuencia básica de estados y respuesta óptica diferencial con/sin dedo.

**Pendiente:** recuperar estabilidad del I2C; validar onda PPG pulsátil; obtener la tasa objetivo de muestreo; calibrar HX711; convertir NTC a temperatura; implementar filtros y clasificación; implementar BLE; validar operación autónoma con powerbank y autonomía.

## Cómo abrir un sketch

En Arduino IDE, abre la carpeta de la prueba y selecciona el archivo `.ino` correspondiente. No abras varios sketches a la vez.

## Convención de commits

Usar mensajes descriptivos, por ejemplo:

- `test: agregar prueba de GPIO`
- `test: registrar respuesta optica del BPW34`
- `fix: recuperar comunicacion I2C`
- `feat: integrar adquisicion PPG multiespectral`

## Nota de seguridad y validación

Los emisores se manejan mediante sus drivers; no conectarlos directamente a GPIO. Verificar alimentación, polaridad, corriente y calentamiento antes de sesiones prolongadas. No mirar directamente los emisores infrarrojos. Los registros experimentales deben anonimizarse.

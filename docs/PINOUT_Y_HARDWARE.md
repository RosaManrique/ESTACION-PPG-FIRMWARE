# Pinout y hardware de prueba

| ESP32-S3 | Función |
|---|---|
| GPIO4 | Habilitación driver LED 660 nm |
| GPIO5 | Habilitación driver LED 730 nm |
| GPIO6 | Habilitación driver LED 850 nm |
| GPIO7 | Habilitación driver LED 940 nm |
| GPIO8 | I2C SDA |
| GPIO9 | I2C SCL |
| GPIO15 | HX711 DOUT |
| GPIO16 | HX711 SCK |

## Bus I2C

- ADS1115: dirección observada `0x48`.
- OLED SSD1306: dirección observada `0x3C`.
- Velocidad utilizada en los sketches: 100 kHz.

## Entradas ADS1115 según el cableado documentado para el proyecto

- A0: PPG_FILTERED.
- A1: VREF_BUF (aprox. 1.65 V según el diseño).
- A2: NTC_SENSE.
- A3: reservado.

La magnitud PPG se obtiene como lectura diferencial A0-A1. Confirmar siempre estas señales contra el esquemático vigente de la PCB antes de cambios de cableado.

## Alimentación

Se documentó puente IN-OUT modificado en la variante de placa usada y se midieron aproximadamente 4.73 V en la entrada de la PCB tras sustituir un jumper de alimentación. No asumir que el pin 5Vin puede suministrar cualquier corriente: dimensionar la fuente y distribución de alimentación según el consumo real de los drivers y módulos. La prueba con powerbank queda pendiente.

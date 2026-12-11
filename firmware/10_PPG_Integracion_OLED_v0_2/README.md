# PPG_Integracion_OLED_v0_2

**Objetivo:** integrar OLED, ADS1115, HX711, cuatro salidas de LED y máquina de estados preliminar.

- OLED SSD1306: 128x64, dirección `0x3C`.
- ADS1115: dirección `0x48`.
- Secuencia: DARK → CH660 → CH730 → CH850 → CH940 → AUX.
- Duración programada: 500 ms por estado; estabilización: 50 ms; una muestra por estado.
- Resultado observado: mensajes de estados en Serial, información en OLED y registros de sensores.
- Limitación: no es todavía firmware final ni muestreo objetivo; no incluye BLE, filtros ni clasificación.
- Incidencia posterior: un escaneo I²C devolvió cero dispositivos; verificar antes de volver a usar esta integración.

**Bibliotecas:** Adafruit GFX Library, Adafruit SSD1306, Adafruit ADS1X15 y HX711 (Bogde).

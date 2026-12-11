# Registro de pruebas y estado del desarrollo

Este archivo documenta los resultados comunicados durante la puesta en marcha. Los resultados se describen como pruebas de banco, no como validación clínica o fisiológica.

## 1. Comunicación y control

- ESP32-S3: sketch inicial imprimió mensajes por Serial a 115200 baudios.
- GPIO4–GPIO7: se verificó alternancia digital y control secuencial de emisores.
- I2C: se detectaron anteriormente OLED `0x3C` y ADS1115 `0x48`.
- I2C: una prueba posterior devolvió cero dispositivos; incidencia pendiente.
- OLED: pantalla SSD1306 de 128x64 mostró texto y contador; posteriormente se integró con estados preliminares.

## 2. Sensores auxiliares

- ADS1115: se obtuvieron lecturas diferenciales A0-A1 y lectura de A2.
- HX711: se obtuvieron cuentas RAW y una línea base. La celda mostró respuesta a cambios, pero no se completó calibración con masas conocidas. No hay conversión validada a gramos/newtons.
- NTC: se obtuvieron lecturas RAW y tensión en A2. No se ha verificado la conversión a temperatura.

## 3. Prueba óptica preliminar

Se ejecutó una prueba con 15 registros por estado (DARK, CH660, CH730, CH850, CH940), leyendo A0, A1 y A0-A1. Se comunicaron las siguientes medias aproximadas de PPG diferencial:

| Canal | Con dedo (mV) | Sin dedo (mV) |
|---|---:|---:|
| 660 nm | 74.7 | 7.02 |
| 730 nm | 139.3 | 4.84 |
| 850 nm | 53.9 | 3.96 |
| 940 nm | 55.5 | 6.53 |

Estas diferencias muestran respuesta óptica dependiente de la condición del sensor. No demuestran por sí solas una onda PPG pulsátil. Debe repetirse el ensayo con condiciones controladas y comprobar la señal pulsátil en el tiempo.

## 4. Muestreo

La prueba de fotodetector consultó A0, A1 y la lectura diferencial de forma secuencial. El intervalo observado fue aproximadamente 62 ms por registro (alrededor de 16 registros/s), por lo que no debe declararse alcanzado el objetivo de 50 muestras/s por longitud de onda.

## 5. Alimentación

- Se modificó el puente IN-OUT de la placa ESP32-S3 conforme a la variante de hardware utilizada.
- Tras el cambio se comunicaron mediciones de aproximadamente 4.76 V en 5Vin y 3.27 V en 3V3 al alimentar desde la laptop.
- Se sustituyó un jumper que presentaba una caída de tensión en la alimentación de la PCB; después del cambio se midieron aproximadamente 4.73 V en la entrada de la PCB.
- La operación desde powerbank y la autonomía aún no se han probado.

## 6. Pendientes de validación

1. Resolver la incidencia actual del bus I2C.
2. Repetir la comparación óptica con condiciones geométricas y ambientales controladas.
3. Capturar y verificar onda PPG pulsátil.
4. Alcanzar y medir la frecuencia de muestreo objetivo.
5. Calibrar la celda de carga y el NTC.
6. Implementar procesamiento, filtros y métricas de calidad.
7. Implementar y probar BLE.
8. Validar operación autónoma con powerbank.

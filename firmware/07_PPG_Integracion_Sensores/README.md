# PPG_Integracion_Sensores

**Objetivo:** lectura periódica conjunta de ADS1115 y HX711 con marca temporal.

- Periodo programado: 500 ms.
- ADS1115: diferencial A0-A1 y canal A2.
- HX711: lectura RAW cuando `is_ready()`.
- Resultado observado: filas CSV con los dos convertidores funcionando en una misma aplicación.
- No incorpora calibración del HX711 ni conversión NTC a °C.

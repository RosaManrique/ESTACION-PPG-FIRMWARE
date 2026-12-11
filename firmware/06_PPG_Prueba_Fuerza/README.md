# PPG_Prueba_Fuerza

**Objetivo:** registrar un valor base RAW al inicio y observar la diferencia (`DELTA`) ante una carga.

- DOUT=GPIO15; SCK=GPIO16.
- El cero se captura con 30 lecturas al iniciar.
- Cada muestra usa promedio de 10 lecturas.
- Resultado observado: HX711 listo, valor base y variaciones de DELTA.
- **Pendiente:** prueba con masa conocida, repetibilidad, tara y factor de calibración. No produce fuerza calibrada.

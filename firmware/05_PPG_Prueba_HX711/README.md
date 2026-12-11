# PPG_Prueba_HX711

**Objetivo:** comprobar comunicación y obtener lecturas RAW de la celda de carga.

- DOUT=GPIO15; SCK=GPIO16.
- Resultado observado: el módulo pasó de un mensaje inicial de no listo a entregar cuentas RAW.
- No realiza tara ni calibración. No convertir sus resultados a gramos o newtons con este sketch.

**Biblioteca:** HX711 (Bogde / bogde).

# PPG_Prueba_ADS1115

**Objetivo:** comprobar el ADS1115 en `0x48`, leer diferencial A0-A1 y canal A2.

- SDA=GPIO8; SCL=GPIO9.
- Ganancia: `GAIN_ONE`.
- Data rate configurado: 128 SPS.
- Resultado observado: ADS1115 detectado y lecturas de A0-A1 y A2 en el Monitor Serie.
- Nota: cuando las entradas no están conectadas a señales acondicionadas, sus lecturas no representan una medición fisiológica válida.

**Biblioteca:** Adafruit ADS1X15.

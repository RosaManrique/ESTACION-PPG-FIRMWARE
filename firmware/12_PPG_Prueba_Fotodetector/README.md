# PPG_Prueba_Fotodetector

**Objetivo:** caracterizar la respuesta óptica inicial del BPW34 y del acondicionamiento analógico al alternar DARK y los cuatro emisores.

- ADS1115 en `0x48`; SDA=GPIO8; SCL=GPIO9.
- Se registran A0, A1 y lectura diferencial A0-A1.
- 15 muestras por estado; 300 ms de estabilización; pausa programada de 50 ms entre muestras.
- Se inicia enviando `T` en el Monitor Serie.
- Resultado observado: se obtuvieron registros para DARK y los cuatro canales, con el dedo y sin el dedo. La tensión diferencial varió claramente según el canal y la condición.
- **Limitación importante:** este sketch realiza tres conversiones ADS por iteración (A0, A1 y diferencial); los tiempos observados fueron de alrededor de 62 ms entre registros. No documentar como 50 muestras/s por canal ni como onda PPG pulsátil validada.
- Bibliotecas: Adafruit ADS1X15.

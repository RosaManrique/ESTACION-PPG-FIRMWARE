# PPG_Prueba_4_LEDs

**Objetivo:** activar secuencialmente los cuatro emisores, un canal a la vez.

- GPIO4=660 nm, GPIO5=730 nm, GPIO6=850 nm, GPIO7=940 nm.
- Tiempo encendido: 3 s; pausa apagado entre canales: 1 s.
- Lógica de control usada: HIGH activo; LOW apagado.
- Resultado observado: los cuatro emisores fueron verificados físicamente. Para 850 y 940 nm se usó una comprobación indirecta porque la cámara/tacto visual no siempre detecta IR, especialmente 940 nm.
- Precaución: no mirar directamente los emisores IR.

# PPG_Prueba_GPIO

**Objetivo:** probar las salidas digitales asignadas a los cuatro controladores LED.

| Canal | GPIO |
|---|---:|
| 660 nm | 4 |
| 730 nm | 5 |
| 850 nm | 6 |
| 940 nm | 7 |

- Resultado observado: secuencia serial y alternancia de GPIO.
- Nota: esta prueba verifica la orden digital; la emisión física se validó después con el sketch de cuatro LED y pruebas independientes de los canales.
- Precaución: las GPIO controlan los drivers; no alimentar directamente los LED desde los pines del ESP32.

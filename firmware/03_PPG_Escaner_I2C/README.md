# PPG_Escaner_I2C

**Objetivo:** detectar periféricos del bus I²C usando SDA=GPIO8 y SCL=GPIO9 a 100 kHz.

**Resultado histórico:** se detectaron OLED `0x3C` y ADS1115 `0x48`.

**Estado actual que debe quedar registrado:** en una prueba posterior el escáner devolvió `Total de dispositivos: 0`. Por ello, no se debe afirmar que el bus esté estable hasta repetir y resolver esa incidencia.

- Bibliotecas: `Wire` (incluida con Arduino-ESP32).
- Monitor Serie: 115200 baudios.

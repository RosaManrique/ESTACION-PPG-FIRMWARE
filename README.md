# Estación PPG Multiespectral

## Descripción del proyecto

La Estación PPG Multiespectral es un sistema electrónico diseñado para la adquisición de señales fotopletismográficas (PPG) mediante iluminación óptica en cuatro longitudes de onda: **660 nm, 730 nm, 850 nm y 940 nm**.

El sistema utiliza un microcontrolador **ESP32-S3-DevKitC-1 N16R8** como unidad central de control. Este coordina la activación secuencial de los emisores ópticos, la adquisición de las señales provenientes del fotodetector **BPW34** y la lectura de variables auxiliares asociadas a las condiciones de medición.

La señal óptica recibida se acondiciona mediante la etapa analógica y se digitaliza con un convertidor **ADS1115**, utilizando una lectura diferencial para obtener la señal PPG respecto a la referencia del circuito. Además, el sistema contempla una celda de carga conectada mediante un **HX711** para supervisar la fuerza de contacto, y un termistor **NTC** para registrar la temperatura.

Una pantalla **OLED SSD1306 de 128 × 64 píxeles** proporciona información local sobre el estado de funcionamiento y el canal óptico activo. La arquitectura contempla la transmisión inalámbrica de los datos hacia una computadora mediante **Bluetooth Low Energy (BLE)** y la alimentación autónoma del dispositivo a través de una fuente externa USB de 5 V.

## Finalidad

El propósito del proyecto es desarrollar una plataforma portátil de adquisición PPG multiespectral que permita registrar señales ópticas correspondientes a diferentes longitudes de onda bajo una secuencia de iluminación controlada.

La incorporación de mediciones de fuerza de contacto y temperatura permite contextualizar las condiciones en las que se obtienen las señales. Los datos adquiridos están destinados al almacenamiento, procesamiento y evaluación de la calidad de las señales PPG, facilitando su análisis posterior.

La estación constituye una plataforma experimental de instrumentación y adquisición biomédica. Sus resultados requieren caracterización y validación experimental, y no deben interpretarse por sí solos como mediciones clínicas o diagnósticas.

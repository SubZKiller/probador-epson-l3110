# Nota de Modificación de Hardware (Medición en Inversa y Directa de Pin 2)

- **`D5` (`GPIO 5`):** **Cable negro** (se desconecta del Pin 16 del flex; ahora funciona como excitador conmutado para `P2`).
- **`D35` (`GPIO 35`):** **Cable café** (sigue conectado al **Pin 2** del flex; lee ADC1_CH7).
- **Resistencia `R2 = 3.3 kΩ`:** Conectada entre **`D5` (cable negro)** y **`D35` (cable café)**.
- **Pin 16 del flex:** Desconectado / libre (quedan 5 tierras activas: `P5, P7, P12, P14, P18`).
- **Recordatorio al flashear:** Desconectar **`D12` (`GPIO 12`)** durante la carga por USB a `115200 baud`.

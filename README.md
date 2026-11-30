# Probador de Bolsillo Epson L3110 / FA04000 (ESP32)

Probador portátil para diagnosticar cabezales de impresión **Epson L3110 / FA04000** mediante conector FFC de 21 pines (paso 1.0 mm), pantalla OLED SSD1306 y LED indicador WS2812B.

## Archivos
- `probador_epson_l3110.ino` — Firmware v2.0 calibrado con cabezal sano real (`±10% ±20 mV`).

## Hardware
- **MCU:** ESP32 DevKit-C (30 pines)
- **Pantalla:** OLED 0.96" I2C SSD1306 (`GM009605 v4.3`, dir. `0x3C`, `VCC` a `5V/VIN`, `SDA` GPIO21, `SCL` GPIO22)
- **LED:** 1× WS2812B (`DIN` en GPIO15, `5V`, `GND`)
- **Pull-up Pin 1:** Resistencia `3.3 kΩ` entre `3V3` y `GPIO34 (D34)`
- **Conector Flex:** FFC 21 pines, paso `1.0 mm` SMD (`HDGC 1.0K-FX-21PWB` / LCSC `C2914080`)
- **Alimentación:** Batería Li-Po 3.7V (`JST-PH 2.0mm`) + cargador `TP4056` USB-C + switch `SS12D00`

## Mapeo de Pines (Flex → ESP32)
| Pin Flex | ESP32 GPIO | Etiqueta | Notas |
|---|---|---|---|
| 1 | GPIO 34 | D34 | + `3.3 kΩ` a `3V3` |
| 2 | GPIO 35 | D35 | Solo entrada |
| 3 | GPIO 36 | VP | Solo entrada (GND cabezal) |
| 4 | GPIO 39 | VN | Solo entrada |
| 5 | GPIO 32 | D32 | GND cabezal |
| 6 | GPIO 33 | D33 | |
| 7 | GPIO 25 | D25 | GND cabezal |
| 8 | GPIO 26 | D26 | Sano ~2535 mV |
| 9 | GPIO 27 | D27 | Sano ~2122 mV |
| 10 | GPIO 14 | D14 | Sano ~2503 mV |
| 11 | GPIO 12 | D12 | **Desconectar al programar por USB** |
| 12 | GPIO 13 | D13 | GND cabezal |
| 13 | GPIO 23 | D23 | Sano ~2548 mV |
| 14 | GPIO 19 | D19 | GND cabezal |
| 15 | GPIO 18 | D18 | Sano ~2604 mV |
| 16 | GPIO 5 | D5 | GND cabezal |
| 17 | GPIO 17 | D17 | Sano ~2611 mV |
| 18 | GPIO 16 | D16 | GND cabezal |
| 19 | GPIO 4 | D4 | Sano 590–635 mV |
| 20 | GPIO 2 | D2 | Sano 670–720 mV |
| 21 | GPIO 3 | RXD | Sano ~2989 mV (prioridad fuga) |

## Estados del LED
- **Azul:** Esperando flex (`GND: 0/6`)
- **Verde:** Cabezal sano (`P19: 590–635 mV`, `P20: 670–720 mV`, pines y tierras OK)
- **Amarillo:** Recuperable (lavar en ultrasonido; desvío máx. `±10% ±20 mV` en `19/20`, o desvío en otro pin sin fuga)
- **Rojo:** Peligro / No recuperable (fuga/caída `>= 250 mV` fuera de `19/20` —prioridad Pin 21—, falta de tierra GND, o `19/20` desviados `>10%`)

## Notas de programación
- Subir a **115200 baud** en Arduino IDE.
- Desconectar **D12 (GPIO12)** durante la carga por USB para evitar errores de MD5 / voltaje de flash.

# Contexto Técnico y Notas del Proyecto — Probador Epson L3110 / FA04000

> **Propósito de este archivo:** Documentar en un solo lugar toda la información técnica, pinout verificado en hardware real, valores de calibración, criterios de diagnóstico y soluciones a problemas encontrados durante el desarrollo, para que tanto tú como cualquier IA/asistente puedan retomar el proyecto al instante sin perder contexto.

---

## 1. Resumen del Proyecto
Probador portátil de bolsillo basado en **ESP32 DevKit-C (30 pines)** para diagnosticar cabezales de impresión **Epson L3110 / FA04000** mediante su cable flex (FFC) de **21 pines (paso `1.0 mm`)**, mostrando el resultado en una pantalla **OLED 0.96"** y un **LED RGB WS2812B**.

---

## 2. Distribución Exacta de Pines (Verificada en Hardware Real)

### Conector Flex 21 Pines ↔ ESP32 DevKit-C (30 Pines)
> **Nota importante:** La lectura se hace midiendo el voltaje en **Pin 1 (`GPIO34 / D34`)** con una resistencia pull-up externa **`R1 = 3.3 kΩ`** conectada a **`3V3`**, mientras se pone cada pin de prueba en `LOW` uno por uno.

| Pin Flex | ESP32 GPIO | Etiqueta Física | Función / Notas |
|---|---|---|---|
| **1** | `GPIO 34` | `D34` | Lectura ADC (`PIN_ADC_1`) + `R1 3.3 kΩ` a `3V3` |
| **2** | `GPIO 35` | `D35` | Solo entrada (sin pull-up interno) |
| **3** | `GPIO 36` | `VP` | Solo entrada — **GND del cabezal** (sin pull-up interno) |
| **4** | `GPIO 39` | `VN` | Solo entrada (sin pull-up interno) |
| **5** | `GPIO 32` | `D32` | **GND del cabezal** (referencia principal de tierra) |
| **6** | `GPIO 33` | `D33` | Pin de prueba (`~3124 mV` en sano) |
| **7** | `GPIO 25` | `D25` | **GND del cabezal** |
| **8** | `GPIO 26` | `D26` | Pin monitoreado en OLED (`~2535 mV` en sano) |
| **9** | `GPIO 27` | `D27` | `~2122 mV` en sano |
| **10** | `GPIO 14` | `D14` | `~2503 mV` en sano |
| **11** | `GPIO 12` | `D12` | ⚠️ **Desconectar al programar por USB** |
| **12** | `GPIO 13` | `D13` | **GND del cabezal** (referencia de respaldo) |
| **13** | `GPIO 23` | `D23` | `~2548 mV` en sano |
| **14** | `GPIO 19` | `D19` | **GND del cabezal** |
| **15** | `GPIO 18` | `D18` | `~2604 mV` en sano |
| **16** | `GPIO 5` | `D5` | **GND del cabezal** |
| **17** | `GPIO 17` | `D17` | `~2611 mV` en sano |
| **18** | `GPIO 16` | `D16` | **GND del cabezal** |
| **19** | `GPIO 4` | `D4` | **Inyector / Diodo principal 19** (`~613 mV` en sano) |
| **20** | `GPIO 2` | `D2` | **Inyector / Diodo principal 20** (`~695 mV` en sano) |
| **21** | `GPIO 3` | `RXD` | **Prioridad máxima de fuga** (`~2989 mV` en sano) |

### Pines de Periféricos
* **OLED 0.96" I2C (`GM009605 v4.3`, controlador `SSD1306`, dir. `0x3C`):**
  * `VCC` → **`5V` (`VIN`)** *(con `3V3` no respondía bien)*
  * `GND` → `GND`
  * `SCL` → **`GPIO 22` (`D22`)**
  * `SDA` → **`GPIO 21` (`D21`)**
  * Orden de pines en el módulo: `GND - VCC - SCL - SDA`
* **LED WS2812B (1 píxel):**
  * `DIN` → **`GPIO 15` (`D15`)**
  * `VCC` → `5V`, `GND` → `GND`

### Distribución Física del ESP32 DevKit-C (30 Pines) Usado
* **Columna Izquierda (arriba → abajo, USB abajo):** `3V3, EN, VP, VN, D34, D35, D32, D33, D25, D26, D27, D14, D12, D13, GND`
* **Columna Derecha (arriba → abajo, USB abajo):** `VIN, GND, D23, D22, TX0, RX0, D21, D19, D18, D5, D17, D16, D4, D2, D15`
  * *(Nota: Este modelo de 30 pines **NO** tiene un `GND` extra en la posición 8 como el de 38 pines; `D19` va en la posición 8 y `D15` queda exacto en la posición 15).*

---

## 3. Descubrimientos Clave de Electrónica y Calibración

### Valores Medidos en Cabezal Sano Real (`calibracion.txt`)
* **`P01` (`D34`) en reposo:** `~2988 – 2996 mV`
* **Pines `5, 6, 7, 12, 14, 16, 18` vs `P1`:** `3124 mV`
* **Pines `11, 21` vs `P1`:** `~2989 mV`
* **Pines con resistencia/caída natural normal vs `P1`:**
  * `P08`: `~2535 mV`
  * `P09`: `~2122 mV`
  * `P10`: `~2503 mV`
  * `P13`: `~2548 mV`
  * `P15`: `~2604 mV`
  * `P17`: `~2611 mV`
* **Diodos principales:**
  * `P19`: `~613 mV` (`610 – 616 mV`)
  * `P20`: `~695 mV` (`689 – 704 mV`)

### Tierras (`GND`) del Cabezal
* Los pines **`3, 5, 7, 12, 14, 16, 18`** están unidos a tierra dentro del cabezal.
* En el firmware se prueban los **6 bidireccionales (`5, 7, 12, 14, 16, 18`)** usando `P5` como referencia (y `P12` de respaldo por si `P5` estuviera abierto).
* Esto permite **detectar si hay un cabezal conectado** aunque `P19` o `P20` tengan un pad hundido sin contacto.

### Limitación de Pines `GPIO 35, 36, 39`
* Son **exclusivamente de entrada** en el ESP32 y no tienen *pull-up* interno.
* **Nunca** deben configurarse como `OUTPUT` ni usarse en escaneos de matriz activos (en versiones iniciales causaban falsos positivos de corto).

---

## 4. Criterio de Diagnóstico (Firmware v2.0)

1. **Azul (`ESPERANDO FLEX...`):** `GND: 0/6` y sin fugas activas.
2. **Rojo (`ESTADO: ¡PELIGRO!` — `NO RECUPERABLE`):**
   * **Prioridad máxima:** Cualquier caída **`>= 250 mV`** por debajo del valor sano en pines `2–18` o **`21`** (el **Pin 21** siempre tiene prioridad sobre los demás).
   * Falta de continuidad en cualquiera de los 6 pines de tierra (`5, 7, 12, 14, 16, 18`).
   * `P19` o `P20` desviados **más de `±10% ±20 mV`** respecto al cabezal sano (`P19` fuera de `532–694 mV`, `P20` fuera de `605–784 mV`).
3. **Verde (`ESTADO: CABEZAL SANO`):**
   * Todas las 6 tierras OK.
   * Todos los pines `2–18, 21` dentro de `±10% ±20 mV` de su nominal.
   * `P19` en **`590 – 635 mV`** y `P20` en **`670 – 720 mV`**.
   * Muestra lectura de `P19`, `P20` y `P8`.
4. **Amarillo (`ESTADO: RECUPERABLE`):**
   * Sin peligros ni fugas, tierras OK y `19/20` dentro de `±10% ±20 mV`, pero con desvío en algún pin (ej. `P8` en `3124 mV` vs `2535 mV` sano) o `19/20` fuera del rango fino verde. Muestra lectura de `P8`.

---

## 5. Problemas Resueltos (Para Evitar Repetirlos)
* **Error `MD5 mismatch` al flashear:** Usar velocidad **`115200 baud`** en Arduino IDE y **desconectar el pin `D12` (`GPIO 12`)** durante la carga por USB (es pin de *strapping* de voltaje de flash).
* **Error `undefined reference to setup() / loop()`:** Usar `Archivo → Nuevo sketch`, pegar el código y guardar antes de compilar si la caché de Arduino IDE queda corrupta.
* **OLED sin respuesta:** Alimentar la OLED con **`5V (VIN)`** en lugar de `3V3`.
* **Lecturas fantasma (~142 mV) en conector reciclado:** Si el conector FFC se extrae de una placa madre de impresora, cortar las pistas de cobre que iban hacia los transistores de la placa.

---

## 6. Especificaciones de PCB y Componentes Portátiles
* **Conector FFC 21P compatible en LCSC/JLCPCB:** `HDGC 1.0K-FX-21PWB` (código LCSC **`C2914080`**, SMD horizontal, contacto inferior, paso `1.0 mm`).
* **Versión CNC / Baquela `7 × 10 cm`:** Tamaño **`66 × 94 mm`**, pistas `0.4 mm`, separación `0.25 mm`, `J1_FFC` rotado `180°` en el borde superior mirando hacia afuera, `J2_OLED` abajo centro, `J3_LED` abajo izquierda, `R1` vertical a la derecha, zócalos del ESP32 en la cara inferior (`Bottom` espejeado).
* **Alimentación portátil (opcional/externa):** Batería Li-Po `3.7 V` (`800–1000 mAh`, `JST-PH 2.0 mm`, ej. `C131337`), módulo `TP4056` USB-C de 6 pines con protección (`B+`, `B-`, `OUT+`, `OUT-`) y switch deslizante `SS12D00G6` (paso `2.54 mm`, ej. `C50377150`).

---

## 7. Estado Actual / Validación en Curso (Reporte Caso Aplicado — ECOLORS Impresoras)
* **Proyecto académico:** *Estación modular de diagnóstico rápido de cabezales – ECOLORS Impresoras* (Edgar Felipe Reinoso Batanelo y Rodolfo Esteban Gutierrez Aragon · Tutor: William Londoño · Noviembre de 2026).
* **Firmware actual en `probador_epson_l3110.ino`:** Incluye la línea `LOG|ESTADO|GND:X/6|P5:...,P21:...` por Serial (`115200 baud`) para registrar automáticamente las lecturas de todos los pines de los cabezales de prueba.
* **Próximo paso al retomar en el portátil con Arduino:**
  1. Subir `probador_epson_l3110.ino` al ESP32 (`115200 baud`, desconectando `D12`).
  2. Medir cada cabezal de prueba y guardar la salida `LOG|...` del Monitor Serial junto con su estado real (bueno, gastado/tapado o dañado).
  3. Usar esas mediciones para completar la **Sección 3 (Validación)**, la **Sección 2 (Montaje, cambios Ver.0→Ver.1 y Manual de Uso)** y los **10 casos del Piloto** del reporte.

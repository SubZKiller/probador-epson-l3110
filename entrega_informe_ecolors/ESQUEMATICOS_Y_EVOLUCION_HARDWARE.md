# Esquemáticos y Tablas de Conexión — Evolución de Hardware y Versión Final PCB CNC

Este documento recoge la evolución completa de hardware del probador de cabezales **Epson L3110 / FA04000**, desde la prueba directa inicial hasta la versión final implementada sobre **baquela doble cara con archivos Gerber CNC (`66 × 94 mm`)**.

---

## Resumen de Evolución (4 Versiones + PCB CNC Final)

| Versión | Arquitectura | Resistencias | Pines medidos | Limitación superada |
|---|---|---|---|---|
| **V1** | Conexión directa a placa madre de impresora | N/A (circuito de placa) | 21 pines directo a drivers | Riesgo de quemar transistores (`~42 V`) y sin lectura cuantitativa en `mV` |
| **V2** | Prototipo mínimo de **4 pines soldados sobre un flex** → ESP32 | `1× 3,3 kΩ` (`R1`) | 4 puntos (`P1, GND, P19, P20`) | No detectaba fugas en pines auxiliares (`P21`, `P5–P18`) ni caída en `P2` |
| **V3** | Estación completa **21 pines** + OLED + WS2812B (`Firmware v2.0`) | `1× 3,3 kΩ` (`R1`) | `P5–P21` vs `P1` + `6/6` GND | No detectaba cortos en polaridad inversa sobre `P2` (`INPUT_ONLY`, caso `rev`) |
| **V4** | Estación **21 pines con medición inversa `P2`** (`Firmware v2.1 → v2.3`) | **`2× 3,3 kΩ`** (`R1` y `R2`) | `P5–P15, P17–P21` vs `P1` + **`P2` directa/inversa** + `5/5` GND | Detecta fugas `P2 ↔ P20/P19` (`rev`), acepta nuevos (`J/A`) y usados (`JS`), promedio `16×` ADC |
| **Final (PCB)** | **Baquela doble cara CNC (`Gerber_probador_l3110_cnc_2026-11-26.zip`)** | Base `R1` + adaptación `R2` para V4 | Todos los conectores integrados sin protoboard | Elimina falsos contactos de cables jumper y estandariza el uso en taller |

---

## Versión 1 — Conexión Directa a la Placa Madre (Proceso Inicial)

### Esquemático de Bloques
```text
[ Cabezal Epson FA04000 ] ══(Flex 21 pines)══► [ Conector FFC en Placa Madre Impresora ]
                                                        │
                                                        ▼
                                            [ Transistores / Driver IC (~42 V) ]
```

### Tabla de Conexión / Operación V1
| Elemento | Conexión física | Función | Riesgo / Resultado |
|---|---|---|---|
| Cabezal (`FA04000`) | Flex de 21 pines insertado directo en la placa madre de prueba | Comprobación funcional directa por encendido/impresión | Si el cabezal tiene fuga/corto (`P2 ↔ P20`, `P21`), **quema los transistores de la placa madre** |
| Instrumentación | Sin lectura digital por pin (o multímetro manual ocasional) | Determinar si imprime o da error | Requiere desmontaje completo; tiempos de espera hasta de 4–8 días en taller |

---

## Versión 2 — Prototipo Reducido de 4 Pines Soldado sobre Flex (`Ver.0` inicial)

En esta segunda etapa se retiró el cabezal de la placa madre y se soldaron **4 cables directamente sobre un cable flex** hacia el ESP32 para medir la caída tipo diodo de los dos inyectores principales (`P19` y `P20`) contra `P1` y `GND`, limitando la corriente mediante `R1 = 3,3 kΩ`.

### Esquemático V2 (4 Pines Soldados sobre Flex)
```text
ESP32 3V3 ────[ R1: 3,3 kΩ ]────┬──── Pin 1 del Flex (lectura ADC + pull-up)
                                │
ESP32 ADC (GPIO 34 / D34) ──────┘

ESP32 GPIO (D4)  ──────────────────── Pin 19 del Flex (Inyector / Diodo 19)
ESP32 GPIO (D2)  ──────────────────── Pin 20 del Flex (Inyector / Diodo 20)
ESP32 GND / Ref  ──────────────────── Tierra del Flex (ej. Pin 5 / GND cabezal)
```

### Tabla de Conexión V2 (4 Puntos del Flex)
| Pin soldado en Flex | Nodo / Función en el cabezal | Conexión hacia ESP32 | Propósito |
|---|---|---|---|
| **Pin 1** | Común de lectura (`V_ref`) | `GPIO 34 (D34)` + `R1 (3,3 kΩ)` a `3V3` | Medir voltaje de caída en `mV` sin superar `1 mA` |
| **Pin GND (ej. Pin 5)** | Tierra interna del cabezal | Referencia `GND` / GPIO de control | Cerrar referencia de tierra y verificar presencia |
| **Pin 19** | Canal / diodo principal 19 | GPIO digital en `LOW` durante prueba (`D4`) | Leer caída nominal (`~616 mV` sano) |
| **Pin 20** | Canal / diodo principal 20 | GPIO digital en `LOW` durante prueba (`D2`) | Leer caída nominal (`~689 mV` sano) |

**Limitación observada:** Al usar solo 4 hilos soldados sobre el flex, no detectaba fugas en pines críticos como **`P21`** o **`P5–P18`**, ni verificaba continuidad de todas las tierras cuando un pad estaba hundido, y la soldadura directa sobre el flex era frágil.

---

## Versión 3 — Estación Completa de 21 Pines con 1 Resistencia (`Ver.1 / Firmware v2.0`)

Se incorporó un **conector FFC de 21 pines (paso `1,0 mm`)**, pantalla **OLED 0,96" (`5 V`)**, LED **WS2812B** y el mapeo completo de los 21 pines al **ESP32 DevKit-C (30 pines)** con **`R1 = 3,3 kΩ`**.

### Esquemático V3 (21 Pines, 1 Resistencia `R1`)
```text
                  +3V3 ──[ R1: 3,3 kΩ ]──┬── D34 (GPIO 34) ──── Pin 1 (Flex)
                                         └── (Lectura ADC P1)

Conector FFC 21P (1.0 mm)                ESP32 DevKit-C (30 Pines)
─────────────────────────                ─────────────────────────
Pin 1   ────────────────────────────────► D34 (GPIO 34) + R1 a 3V3
Pin 2   ────────────────────────────────► D35 (GPIO 35 - INPUT_ONLY)
Pin 3   ────────────────────────────────► VP  (GPIO 36 - INPUT_ONLY, GND cabezal)
Pin 4   ────────────────────────────────► VN  (GPIO 39 - INPUT_ONLY)
Pines 5, 7, 12, 14, 16, 18 (GND cabezal)► D32, D25, D13, D19, D5, D16 (6/6 GND)
Pines 6, 8, 9, 10, 11, 13, 15, 17       ► D33, D26, D27, D14, D12*, D23, D18, D17
Pines 19, 20, 21                        ► D4, D2, RX0 (GPIO 3)

Periféricos:
OLED SSD1306 (0x3C): VCC─►5V(VIN), GND─►GND, SCL─►D22(GPIO22), SDA─►D21(GPIO21)
LED WS2812B:         VCC─►5V(VIN), GND─►GND, DIN─►D15(GPIO15)
*Nota: desconectar D12 (GPIO 12) al programar por USB (115200 baud).
```

### Tabla de Conexión Completa V3 (21 Pines del Flex)
| Pin Flex | ESP32 GPIO | Etiqueta física | Rol en V3 (`v2.0`) |
|---|---|---|---|
| **1** | `GPIO 34` | `D34` | Lectura ADC (`PIN_ADC_1`) + **`R1 = 3,3 kΩ` a `3V3`** |
| **2** | `GPIO 35` | `D35` | Solo entrada (omitido en escaneo V3) |
| **3** | `GPIO 36` | `VP` | Solo entrada (GND cabezal) |
| **4** | `GPIO 39` | `VN` | Solo entrada (omitido en escaneo V3) |
| **5** | `GPIO 32` | `D32` | **GND cabezal (1/6)** — referencia principal |
| **6** | `GPIO 33` | `D33` | Pin de prueba |
| **7** | `GPIO 25` | `D25` | **GND cabezal (2/6)** |
| **8** | `GPIO 26` | `D26` | Pin de señal |
| **9** | `GPIO 27` | `D27` | Pin de señal |
| **10** | `GPIO 14` | `D14` | Pin de señal |
| **11** | `GPIO 12` | `D12` | Pin de prueba (**desconectar al flashear por USB**) |
| **12** | `GPIO 13` | `D13` | **GND cabezal (3/6)** — referencia de respaldo |
| **13** | `GPIO 23` | `D23` | Pin de señal |
| **14** | `GPIO 19` | `D19` | **GND cabezal (4/6)** |
| **15** | `GPIO 18` | `D18` | Pin de señal |
| **16** | `GPIO 5` | `D5` | **GND cabezal (5/6)** |
| **17** | `GPIO 17` | `D17` | Pin de señal |
| **18** | `GPIO 16` | `D16` | **GND cabezal (6/6)** |
| **19** | `GPIO 4` | `D4` | Inyector / Diodo principal 19 |
| **20** | `GPIO 2` | `D2` | Inyector / Diodo principal 20 |
| **21** | `GPIO 3` | `RX0` | Prioridad máxima de fuga |

---

## Versión 4 — 21 Pines con Medición Inversa en `P2` y 2 Resistencias (`Firmware v2.1 → v2.3`)

Para detectar cortos en polaridad inversa entre **Pin 2 y Pin 20** (falla que quema transistores de placa madre, caso `rev`), se liberó **`D5` (`GPIO 5`)** desconectando la tierra redundante `Pin 16` (conservando `5/5` tierras en `P5, P7, P12, P14, P18`) y se agregó una segunda resistencia **`R2 = 3,3 kΩ` entre `D5` (cable negro) y `D35` (cable café / Pin 2 flex)**.

### Esquemático V4 (21 Pines, 2 Resistencias `R1` y `R2`)
```text
Circuito 1 (lectura P1):
   +3V3 ────[ R1: 3,3 kΩ ]────┬──── D34 (GPIO 34, ADC1) ◄──── Pin 1 del Flex

Circuito 2 (medición directa e inversa en P2):
   D5 (GPIO 5, cable negro) ──[ R2: 3,3 kΩ ]──┬── D35 (GPIO 35, ADC1, cable café) ◄── Pin 2 del Flex
   (Pin 16 del Flex queda desconectado)       │
                                              └── P20(D2) / P19(D4) / P5(D32) conmutan HIGH/LOW
   * Polaridad Inversa P20->P2: D2=HIGH (3,3V), D5=LOW (0V vía R2) -> D35 lee fuga en mV
   * Polaridad Directa P2->P20: D5=HIGH (3,3V vía R2), D2=LOW (0V) -> D35 lee caída directa en mV
```

### Tabla de Cambios de Conexión en V4 respecto a V3
| Elemento / Pin | En V3 (`v2.0`) | En V4 (`v2.1 → v2.3`) | Motivo técnico |
|---|---|---|---|
| **Pin 16 del Flex** | Conectado a `D5` (`GPIO 5`) | **Desconectado (libre)** | Liberar un GPIO bidireccional; el cabezal sigue validándose con `5/5` tierras (`P5, P7, P12, P14, P18`) |
| **`D5` (`GPIO 5`, cable negro)** | Lectura de tierra `P16` | **Excitador `PIN_CTRL_P2` vía `R2 = 3,3 kΩ`** | Inyectar `HIGH` o `LOW` limitado a `≤ 1 mA` hacia `P2` (y `INPUT` alta impedancia cuando no se mide `P2`) |
| **`D35` (`GPIO 35`, cable café)** | Solo entrada sin carga | **Lectura `PIN_ADC_2` unida a `Pin 2` + `R2`** | Leer tensión exacta en `mV` sobre `P2` en polaridad directa e inversa |
| **Todos los demás pines** | Igual que tabla V3 | **Sin cambios** | Compatibilidad total con OLED (`5 V`), WS2812B (`D15`), `R1` (`3,3 kΩ`) y pines `P1, P5–P15, P17–P21` |

---

## Versión Final de Implementación Física — PCB CNC en Baquela Doble Cara (Gerber)

La versión definitiva de fabricación física corresponde al diseño **PCB en baquela doble cara (`66 × 94 mm`, sobre lámina `7 × 10 cm`)** contenido en `anexos_y_plantillas/Gerber_probador_l3110_cnc_2026-11-26.zip` y `PCB_probador_l3110_cnc_2026-11-26.pdf`, diseñado para fresado/quemado y perforado CNC (pistas `0,4 mm`, separación `0,25 mm`, 4 perforaciones de montaje `H1–H4`).

### Disposición Física de Componentes en la Baquela (`FlyingProbeTesting.json`)
| Designador | Capa de montaje | Ubicación en PCB | Descripción |
|---|---|---|---|
| **`J1_FFC`** | Top (`T`, rotado `180°`) | Borde superior centro | Conector SMD FFC 21 pines, paso `1,0 mm`, entrada del flex hacia afuera |
| **`ESP32_L` / `ESP32_R`** | Bottom (`B`, espejeado) | Centro (2 regletas × 15 pines) | Zócalos para ESP32 DevKit-C de 30 pines montado por la cara inferior |
| **`R1_3.3k`** | Top (`T`, vertical `90°`) | Lateral derecho | Resistencia `3,3 kΩ` entre `+3V3` y `FFC_1` |
| **`J2_OLED`** | Top (`T`) | Borde inferior centro | Conector hembra 4 pines para OLED 0,96" (`GND - +5V - SCL - SDA`) |
| **`J3_LED`** | Top (`T`) | Esquina inferior izquierda | Conector 3 pines para LED WS2812B (`+5V - LED_DIN - GND`) |
| **`H1` a `H4`** | Pasante (`T/B`) | 4 esquinas | Agujeros de fijación mecánica a carcasa/base |

### Tabla Exacta de Redes y Pines de la PCB CNC (Gerber `2026-11-26`)
| Red (Netlist Gerber) | Pin en ESP32 (PCB) | Señal ESP32 | Pin en Conectores (`J1_FFC`, `J2_OLED`, `J3_LED`, `R1`) |
|---|---|---|---|
| **`+3V3`** | `ESP32_L_1` | `3V3` | `R1_3.3k_1` |
| **`+5V`** | `ESP32_R_1` | `VIN (5 V)` | `J2_OLED_2` (`VCC`) y `J3_LED_1` (`VCC`) |
| **`GND`** | `ESP32_L_15`, `ESP32_R_2` | `GND` | `J2_OLED_1` (`GND`) y `J3_LED_3` (`GND`) |
| **`FFC_1`** | `ESP32_L_5` | `D34 (GPIO 34)` | `J1_FFC_1` y `R1_3.3k_2` |
| **`FFC_2`** | `ESP32_L_6` | `D35 (GPIO 35)` | `J1_FFC_2` |
| **`FFC_3`** | `ESP32_L_3` | `VP (GPIO 36)` | `J1_FFC_3` |
| **`FFC_4`** | `ESP32_L_4` | `VN (GPIO 39)` | `J1_FFC_4` |
| **`FFC_5`** | `ESP32_L_7` | `D32 (GPIO 32)` | `J1_FFC_5` |
| **`FFC_6`** | `ESP32_L_8` | `D33 (GPIO 33)` | `J1_FFC_6` |
| **`FFC_7`** | `ESP32_L_9` | `D25 (GPIO 25)` | `J1_FFC_7` |
| **`FFC_8`** | `ESP32_L_10` | `D26 (GPIO 26)` | `J1_FFC_8` |
| **`FFC_9`** | `ESP32_L_11` | `D27 (GPIO 27)` | `J1_FFC_9` |
| **`FFC_10`** | `ESP32_L_12` | `D14 (GPIO 14)` | `J1_FFC_10` |
| **`FFC_11`** | `ESP32_L_13` | `D12 (GPIO 12)` | `J1_FFC_11` |
| **`FFC_12`** | `ESP32_L_14` | `D13 (GPIO 13)` | `J1_FFC_12` |
| **`FFC_13`** | `ESP32_R_3` | `D23 (GPIO 23)` | `J1_FFC_13` |
| **`SCL`** | `ESP32_R_4` | `D22 (GPIO 22)` | `J2_OLED_3` (`SCL`) |
| **`FFC_21`** | `ESP32_R_6` | `RX0 (GPIO 3)` | `J1_FFC_21` |
| **`SDA`** | `ESP32_R_7` | `D21 (GPIO 21)` | `J2_OLED_4` (`SDA`) |
| **`FFC_14`** | `ESP32_R_8` | `D19 (GPIO 19)` | `J1_FFC_14` |
| **`FFC_15`** | `ESP32_R_9` | `D18 (GPIO 18)` | `J1_FFC_15` |
| **`FFC_16`** | `ESP32_R_10` | `D5 (GPIO 5)` | `J1_FFC_16` *(ver nota de adaptación V4 abajo)* |
| **`FFC_17`** | `ESP32_R_11` | `D17 (GPIO 17)` | `J1_FFC_17` |
| **`FFC_18`** | `ESP32_R_12` | `D16 (GPIO 16)` | `J1_FFC_18` |
| **`FFC_19`** | `ESP32_R_13` | `D4 (GPIO 4)` | `J1_FFC_19` |
| **`FFC_20`** | `ESP32_R_14` | `D2 (GPIO 2)` | `J1_FFC_20` |
| **`LED_DIN`** | `ESP32_R_15` | `D15 (GPIO 15)` | `J3_LED_2` (`DIN`) |

> **Nota importante sobre la versión final en baquelita / Gerber + Firmware `v2.3`:**  
> El archivo Gerber del `2026-11-26` corresponde al trazado base de **21 pines con `R1_3.3k`** (V3). Para ejecutar el firmware final **`v2.3` (V4 con prueba inversa en `P2`)** sobre la misma baquelita final:
> 1. Se interrumpe la pista `FFC_16` entre `J1_FFC_16` y `ESP32_R_10 (D5)`.
> 2. Se suelda **`R2 = 3,3 kΩ`** entre los pads **`ESP32_R_10 (D5)`** y **`ESP32_L_6 (D35 / FFC_2)`** (o se incluye directamente en la revisión del Gerber final de producción).

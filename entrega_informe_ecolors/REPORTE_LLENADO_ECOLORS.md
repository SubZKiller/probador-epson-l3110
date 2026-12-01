# Avance Diligenciado — Reporte del Caso Aplicado (ECOLORS Impresoras)

> **Proyecto:** Estación modular de diagnóstico rápido de cabezales – ECOLORS Impresoras  
> **Proponentes:** Edgar Felipe Reinoso Batanelo y Rodolfo Esteban Gutierrez Aragon · **Tutor:** William Londoño · **Fecha de pruebas piloto:** 30 de noviembre de 2026  
> **Nota:** Los campos marcados como `[COMPLETAR TALLER]` requieren el dato administrativo/fotográfico real de ECOLORS o de facturas.

---

## SECCIÓN 2. Estación y montaje (Sección 4.2 y Anexo)

### 2.1 Lista de instrumentos y materiales usados (4.2)
| Categoría | Elemento / Especificación | Función en la estación | Precio / Factura |
|---|---|---|---|
| Microcontrolador | ESP32 DevKit-C (30 pines, USB-Serial CH340) | Control de escaneo por pines, lectura ADC en mV, diagnóstico y salida Serial | `$54.000 COP` |
| Pantalla | OLED 0.96" I2C SSD1306 (`GM009605 v4.3`, dir. `0x3C`, `VCC` a `5V/VIN`, `SDA=GPIO21`, `SCL=GPIO22`) | Visualización local de estado, voltaje en `P19/P20`, fugas y alertas `>= 40 mV` | `$22.000 COP` |
| Indicador visual | 1× LED RGB WS2812B (`DIN` en `GPIO 15`, `5V`, `GND`) | Semáforo rápido de estado (Azul / Verde / Amarillo / Rojo) | `[COMPLETAR FACTURA]` |
| Conector de prueba | Conector FFC 21 pines, paso `1.0 mm` (reciclado / ref. `HDGC 1.0K-FX-21PWB`, LCSC `C2914080`) | Interfaz física sin daño hacia el flex del cabezal Epson L3110 / FA04000 | `[COMPLETAR / RECICLADO]` |
| Resistencias | 2× resistencias `3.3 kΩ` (`R1` en `3V3 ↔ GPIO34`; `R2` en `D5 ↔ GPIO35`, código naranja-naranja-rojo-dorado) | `R1`: pull-up de lectura en `P1`; `R2`: limitación de corriente (`≤ 1 mA`) y excitación directa/inversa en `P2` | `[COMPLETAR FACTURA]` |
| Cableado de prototipo | Cables jumper × 60 (`$4.000 COP` cada 10) | Interconexión modular en prototipo Ver.0 / Ver.1 | `$24.000 COP` |
| Placa PCB / Montaje | Baquela doble cara (`$3.000 COP` unidad) + quemado y perforado CNC (`$100.000 COP`) | Montaje definitivo en PCB `66×94 mm` | `$103.000 COP` |
| Instrumento auxiliar | Multímetro digital (escala diodo / continuidad) | Verificación cruzada en laboratorio de pines `P2 ↔ P20` y calibración | Ya disponible en taller |
| Software / Registro | Arduino IDE + Monitor Serial (`115200 baud`) | Carga de firmware y registro automático de líneas `LOG\|...` | N/A (software libre) |
| Alimentación portátil *(opcional)* | Batería Li-Po `3.7 V` (`JST-PH 2.0 mm`) + módulo cargador `TP4056` USB-C + switch `SS12D00` | Operación autónoma de bolsillo sin PC | `[COMPLETAR SI APLICA]` |

---

### 2.2 Lista de cambios frente al prototipo Ver.0 (4.2)
1. **Alimentación estable de pantalla OLED (`Ver.0 → Ver.1`):** se cambió `VCC` de la OLED de `3.3 V` a `5 V (VIN)`, eliminando fallos de encendido e inicialización I2C.
2. **Aislamiento de pines `INPUT_ONLY` del ESP32 (`Ver.0 → Ver.1`):** `GPIO 35, 36, 39` (`P2, P3, P4`) se excluyeron del escaneo de salida `LOW` y `INPUT_PULLUP`, eliminando falsos positivos de corto.
3. **Aislamiento de conector FFC reciclado (`Ver.0 → Ver.1`):** se cortaron las pistas residuales de la placa donante para eliminar lecturas fantasma (`~142 mV`).
4. **Detección robusta de conexión por tierras (`Ver.1 / v2.0`):** verificación de continuidad entre tierras del cabezal (`P5` referencia con respaldo en `P12`) para detectar inserción del flex incluso si `P19` o `P20` tienen pad hundido o abierto.
5. **Manejo del pin de strapping `D12` (`GPIO 12`):** se documentó desconectar `D12` al programar por USB (`115200 baud`) para evitar errores `MD5 mismatch` / voltaje de flash.
6. **Corrección para cabezales nuevos (`v2.0 → v2.1`):** las pruebas con cabezales nuevos (`j` y `A`) demostraron que `P8, P9, P10, P13, P15, P17` marcan `3124 mV` (alta impedancia sin fuga), mientras en usados funcionales (`js`) caen a `2326–2655 mV`. Se ajustó la lógica para aceptar ambos perfiles como `SANO` sin generar falsos `RECUPERABLE`.
7. **Medición bidireccional de `Pin 2` (`v2.0 → v2.1`):** se liberó `P16` de `D5` (manteniendo `5/5` tierras `P5, P7, P12, P14, P18`) y se añadió `R2 = 3.3 kΩ` entre `D5` y `D35` (`P2`). Esto permitió detectar fugas en inversa `P2 ↔ P20` (como el cabezal `rev` que quemó transistores en placa madre, saltando de `142 mV` sano a `2639 mV`).
8. **Estabilización ADC y calibración fina (`v2.1 → v2.2 / v2.3`):** promedio de `16` lecturas por pin para eliminar parpadeos por ruido ADC de una muestra (`±14 mV`), calibración con los 3 cabezales sanos confirmados (`J`, `JS`, `A`: `P19=616 mV`, `P20=689 mV`), tolerancia `≤ 8 mV` para `SANO`, `9–15 mV` para `RECUPERABLE`, `> 15 mV` para `PELIGRO`, y visualización en OLED de cualquier desviación `≥ 40 mV`.

---

### 2.3 Manual de uso (Anexo)

#### Conexiones principales (ESP32 DevKit-C 30 pines — configuración `v2.1+`)
- **Lectura principal (`P1`):** `Pin 1` del flex → `GPIO 34 (D34)` con resistencia pull-up `R1 = 3.3 kΩ` hacia `3V3`.
- **Prueba bidireccional `P2`:** `Pin 2` del flex → `GPIO 35 (D35)` unido mediante resistencia `R2 = 3.3 kΩ` a `GPIO 5 (D5)` (`Pin 16` del flex queda sin conectar).
- **Tierras probadas (`5/5`):** `P5 (D32)`, `P7 (D25)`, `P12 (D13)`, `P14 (D19)`, `P18 (D16)`.
- **Líneas de señal e inyectores:** `P6 (D33)`, `P8 (D26)`, `P9 (D27)`, `P10 (D14)`, `P11 (D12)`, `P13 (D23)`, `P15 (D18)`, `P17 (D17)`, `P19 (D4)`, `P20 (D2)`, `P21 (RXD/GPIO3)`.
- **Periféricos:** OLED SSD1306 en `5V/VIN`, `GND`, `SDA=GPIO21`, `SCL=GPIO22` (`0x3C`); LED WS2812B en `5V`, `GND`, `DIN=GPIO15`.

#### Pasos de operación en taller
1. **Encendido y autodiagnóstico:** Conectar la estación por USB (`5 V`) o batería. Verificar en la OLED el mensaje `TEST PADS PCB` → `PADS PCB + R2: [OK]` y LED en **Azul** (`ESPERANDO FLEX...`).
2. **Inspección previa del flex:** Revisar visualmente que el cable flex del cabezal no tenga pistas dobladas, sulfatadas o quemadas y secar residuos visibles de tinta.
3. **Inserción del cabezal:** Insertar el flex de 21 pines recto y firme hasta el tope del conector FFC (con contactos orientados según el conector).
4. **Lectura del diagnóstico (1–2 s):**
   - **Verde (`CABEZAL SANO`):** Tierras OK, `P19/P20` dentro de tolerancia sana, sin fugas en `P5–P21` ni en `P2`. Apto para prueba de impresión o limpieza preventiva.
   - **Amarillo (`RECUPERABLE`):** Sin cortos peligrosos ni fugas graves; desviación moderada en `P19/P20` o en un pin auxiliar. Candidato a lavado con líquido limpiador / ultrasonido antes de montar en impresora.
   - **Rojo (`¡PELIGRO! - NO RECUPERABLE`):** Fuga/corto en líneas de señal (`P21`, `P5–P18`), falla en `P2 ↔ P20/P19` en inversa, falta de tierra (`GND`) o `P19/P20` abiertos/fuera de rango crítico. **No conectar a placa madre funcional.**
5. **Registro (opcional por PC):** Conectar a `115200 baud` para capturar automáticamente la línea `LOG|ESTADO|GND:...|P5:...,P2I20:...`.

#### Precauciones
- **Prohibido montar en placa madre un cabezal con estado ROJO (`¡PELIGRO!`):** riesgo directo de quemar los transistores/IC de potencia de la impresora.
- **No forzar ni insertar inclinado el flex:** un desplazamiento lateral puede puentear pines adyacentes en el conector `1.0 mm`.
- **Desconectar `D12` (`GPIO 12`) antes de reprogramar el ESP32 por USB:** evita fallos de arranque/flasheo (`MD5 mismatch`).
- **Limitación conocida:** pines `P3` (`GPIO 36`) y `P4` (`GPIO 39`) son solo entrada en el ESP32; ante duda mecánica o falla bajo alta tensión (`~42 V`), complementar con multímetro si se requiere.

---

## SECCIÓN 3. Validación (Sección 4.2 y Tabla 5)

### 3.1 Cabezales de estado conocido, lecturas de voltaje (mV) y clasificación de la estación (`v2.1` — 13 unidades)
*(Lecturas representativas en `mV` capturadas directamente por Monitor Serial a `115200 baud`)*

| # | Cabezal | Estado real conocido | Diagnóstico estación (`v2.1`) | GND | P8 | P11 | P12 | P19 | P20 | P21 | P2I20 | P2D20 | P2I19 | P2D19 | Observación técnica |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | Cabezal dañado #1 | Dañado (falla eléctrica) | **PELIGRO** (Rojo) | 5/5 | 3124 | 3124 | 2846 | 2399 | 3124 | 3124 | 142 | 3124 | 142 | 3124 | Fuga en `P12` (`2838–2856`) y `P19/P20` abiertos (`2117–2399` / `3124`) |
| 2 | `rev` | Dañado (board quemó transistores; multímetro cont. `2↔20` inv. / `550` dir.) | **PELIGRO** (Rojo) | 5/5 | 3124 | 2971 | 3124 | 620 | 689 | 2973 | **2639** | **709** | 142 | **664** | En `v2.0` pasaba como `RECUPERABLE`; `v2.1` lo detecta por `P2I20=2630–2644 mV` |
| 3 | `js` | Bueno (funcional usado de impresora) | **SANO** (Verde) | 5/5 | 2603 | 2979 | 3124 | 610 | 692 | 2994 | 142 | 3124 | 142 | 3124 | Caídas naturales sanas en `P8,P9(2326),P10(2575),P13(2601),P15(2654),P17(2647)` |
| 4 | `j` | Bueno (nuevo en perfecto estado) | **SANO** (Verde) | 5/5 | 3124 | 2977 | 3124 | 613 | 688 | 2974 | 142 | 3124 | 142 | 3124 | `P19:595–623`, `P20:688–695`; validó aceptación de `3124 mV` en nuevos |
| 5 | `A` | Bueno (nuevo en perfecto estado) | **SANO** (Verde) | 5/5 | 3124 | 2973 | 3124 | 617 | 689 | 2959 | 142 | 3124 | 142 | 3124 | `P19:617–634`, `P20:688–691`, `P2I19:142–153` |
| 6 | `Marcado 1` | Lote descartado (posible obstruido) | **SANO** (Verde) | 5/5 | 3124 | 2986 | 3124 | 614 | 689 | 2983 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`+2.3` / `+0.5 mV` vs prom. `{A,J,JS}`); candidato a ultrasonido |
| 7 | `Marcado 2` | Lote descartado (posible obstruido) | **SANO** (Verde) | 5/5 | 3124 | 2993 | 3124 | 622 | 692 | 2981 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`+5.3` / `+1.8 mV` vs prom. `{A,J,JS}`) |
| 8 | `Marcado 3` | Lote descartado (posible obstruido) | **SANO** (Verde) | 5/5 | 3124 | 2978 | 3124 | 626 | 688 | 2974 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`+7.0` / `+1.8 mV` vs prom. `{A,J,JS}`) |
| 9 | `Marcado 4` | Lote descartado (posible obstruido) | **SANO** (Verde) | 5/5 | 3124 | 2980 | 3124 | 619 | 689 | 2972 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`+4.8` / `+2.8 mV` vs prom. `{A,J,JS}`) |
| 10 | `Marcado 5` | Lote descartado (posible obstruido) | **SANO** (Verde) | 5/5 | 3124 | 2973 | 3124 | 618 | 702 | 2984 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`-2.7` / `+8.5 mV` vs prom. `{A,J,JS}`) |
| 11 | `Marcado 6` | Lote descartado (posible obstruido) | **SANO** (Verde) | 5/5 | 3124 | 2973 | 3124 | 622 | 687 | 2966 | 142 | 3124 | 142 | 3124 | Validado también en `v2.2`: `P19:622–623`, `P20:690–691` (`±1 mV` estabilidad) |
| 12 | `Marcado 7` | Dañado (del lote descartado) | **PELIGRO** (Rojo) | 5/5 | 3124 | 3124 | 3124 | 621 | **3124** | 3124 | 142 | 3124 | 142 | 3124 | `P20` abierto en `3124 mV` (`+2434.8 mV` sobre sano); `P19` normal |
| 13 | `Marcado 8` | En uso / aún con tinta | **SANO / RECUP.** | 5/5 | 3124 | 2981 | 3124 | 614 | 696 | 2986 | 142 | 3124 | 142 | 3124 | 2 muestras `SANO`, 3.ª muestra `RECUPERABLE` por caída puntual de `P20` a `644 mV` (`-45 mV`) |

*(Referencia adicional medida en `v2.0` antes del mod `P2`: Cabezal dañado por continuidad en Pin 21 → **PELIGRO**, `GND:6/6`, fuga en `P5–P18` `1998–2282 mV`, `P19:2958 mV`, `P20:2935 mV`).*

---

### 3.2 Los 10 casos de la prueba piloto (Sección 4 — Formato del Anexo)

#### Caso n.º 1 (Piloto con estación — Cabezal `js`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110 (equipo de prueba funcional)
- **Marca y modelo del cabezal:** Epson FA04000 (`js`)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. Equipo funcional de referencia / revisión preventiva]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:35]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:36 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min (lectura continua en ~2 s por ciclo)
- **Número de pruebas repetidas:** 0
- **Número de desmontajes:** 1 (conexión directa del flex a la estación)
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5:3124, P6:3124, P7:3124, P8:2603, P9:2326, P10:2575, P11:2979, P12:3124, P13:2601, P14:3124, P15:2654, P17:2647, P18:3124, P19:610, P20:692, P21:2994, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** SANO — Cabezal funcional sin avería eléctrica ni fugas.
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Presenta caídas naturales normales de cabezal usado funcional en `P8, P9, P10, P13, P15, P17` (`2326–2654 mV`). Sirvió como referencia sana funcional.

#### Caso n.º 2 (Piloto con estación — Cabezal `j`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Repuesto / Epson EcoTank L3110
- **Marca y modelo del cabezal:** Epson FA04000 (`j`, nuevo)
- **Síntoma reportado por el cliente:** Cabezal nuevo de referencia para calibración
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:37]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:38 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 1 (verificación de parpadeo puntual por ruido ADC de 1 muestra)
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P10:3124, P11:2977, P12..P15:3124, P17..P18:3124, P19:613, P20:688, P21:2974, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** SANO — Cabezal nuevo en perfecto estado.
- **¿Hubo incidencia o daño? ¿Cuál?:** No (se observó parpadeo puntual a `RECUPERABLE` cuando `P19` marcó `595 mV` sin promediado, corregido posteriormente en `v2.2`).
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Confirmó que los cabezales nuevos presentan `3124 mV` en `P8, P9, P10, P13, P15, P17`.

#### Caso n.º 3 (Piloto con estación — Cabezal `A`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Repuesto / Epson EcoTank L3110
- **Marca y modelo del cabezal:** Epson FA04000 (`A`, nuevo)
- **Síntoma reportado por el cliente:** Cabezal nuevo de referencia para calibración
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:39]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:40 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 0
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P10:3124, P11:2973, P12..P15:3124, P17..P18:3124, P19:617, P20:689, P21:2959, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** SANO — Cabezal nuevo en perfecto estado.
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Replicó exactamente el perfil eléctrico del cabezal nuevo `j` (`P19:617–634 mV`, `P20:688–691 mV`).

#### Caso n.º 4 (Piloto con estación — Cabezal `rev`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110 (placa madre con transistores quemados)
- **Marca y modelo del cabezal:** Epson FA04000 (`rev`)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. Impresora no enciende / quemó transistores de la placa madre]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:31]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:32 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 0 (en `v2.1`; previamente contrastado con multímetro)
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P10:3124, P11:2971, P12..P15:3124, P17..P18:3124, P19:620, P20:689, P21:2973, P2I20:2639, P2D20:709, P2I19:142, P2D19:664, P2IG:995, P2DG:2275`
- **Diagnóstico final (tipo de avería):** PELIGRO / NO RECUPERABLE — Corto/fuga en polaridad inversa entre `Pin 2` y `Pin 20` (`P2I20=2639 mV`).
- **¿Hubo incidencia o daño? ¿Cuál?:** No hubo daño durante la prueba con la estación (la estación protegió el taller al detectar la falla sin montar en otra placa madre).
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Caso crítico que validó la actualización `v2.1`: contra `P1` marcaba normal (`P19:620`, `P20:689`), pero la prueba inversa de `P2` detectó el corto `P2 ↔ P20` que quema transistores.

#### Caso n.º 5 (Piloto con estación — Cabezal Dañado #1 `v2.1`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110
- **Marca y modelo del cabezal:** Epson FA04000 (Dañado #1)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. No imprime / falla eléctrica general]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:30]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:31 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 0
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5:3006, P6:3080, P7:3101, P8:3124, P9:3067, P10:3122, P11:3124, P12:2846, P13:3115, P14:3085, P15:3124, P17:3119, P18:3089, P19:2399, P20:3124, P21:3124, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** PELIGRO / NO RECUPERABLE — Fuga en línea de tierra `P12` (`2838–2856 mV`) y líneas de inyectores `P19` (`2117–2399 mV`) y `P20` (`3124 mV`) abiertas/fuera de rango.
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Detectado en Rojo de inmediato sin necesidad de montar en impresora de prueba.

#### Caso n.º 6 (Piloto con estación — Cabezal `Marcado 1`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110 (lote clasificado como dañado)
- **Marca y modelo del cabezal:** Epson FA04000 (`Marcado 1`)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. Cabezal retirado en paquete de dañados / no imprime]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:43]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:44 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 0
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P10:3124, P11:2986, P12..P15:3124, P17..P18:3124, P19:614, P20:689, P21:2983, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** SANO eléctricamente (candidato a obstrucción de inyectores / recuperación por ultrasonido).
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Pese a provenir de un lote marcado como dañado, sus voltajes están a `+2.3 mV` (`P19`) y `+0.5 mV` (`P20`) del promedio sano `{A, J, JS}`.

#### Caso n.º 7 (Piloto con estación — Cabezal `Marcado 2`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110 (lote clasificado como dañado)
- **Marca y modelo del cabezal:** Epson FA04000 (`Marcado 2`)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. Retirado en lote de dañados / posible tapado]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:45]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:46 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 0
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P10:3124, P11:2993, P12..P15:3124, P17..P18:3124, P19:622, P20:692, P21:2981, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** SANO eléctricamente (candidato a obstrucción / lavado ultrasónico).
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Desviación mínima de `+5.3 mV` (`P19`) y `+1.8 mV` (`P20`) frente al promedio sano `{A, J, JS}`.

#### Caso n.º 8 (Piloto con estación — Cabezal `Marcado 6`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110 (lote clasificado como dañado)
- **Marca y modelo del cabezal:** Epson FA04000 (`Marcado 6`)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. Retirado en lote de dañados / posible tapado]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:53]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:54 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 1 (remedido en `v2.2` a las 18:23 con promedio de 16 muestras)
- **Número de desmontajes:** 1 (2 en total con la remedición `v2.2`)
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P10:3124, P11:2972, P12..P15:3124, P17..P18:3124, P19:623, P20:690, P21:2973, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** SANO eléctricamente (candidato a limpieza / recuperación en ultrasonido).
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** En `v2.2` presentó variación de apenas `±1 mV` (`P19: 622–623`, `P20: 690–691`), a `+6.8 mV` y `+1.1 mV` del promedio `{A, J, JS}`. *(Nota: también se midieron `Marcado 3`, `4` y `5` con resultado igualmente `SANO`).*

#### Caso n.º 9 (Piloto con estación — Cabezal `Marcado 7`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110 (lote clasificado como dañado)
- **Marca y modelo del cabezal:** Epson FA04000 (`Marcado 7`)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. Retirado en lote de dañados / falta de impresión]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:54]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:55 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 0
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P18:3124, P19:621, P20:3124, P21:3124, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** PELIGRO / NO RECUPERABLE — Circuito abierto en línea de inyector `Pin 20` (`3124 mV`, `+2434.8 mV` respecto al nominal `689 mV`).
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Confirmó que dentro del lote "dañado" sí existe al menos un cabezal con avería eléctrica real en `P20` (revisar visualmente que el pad 20 del flex no esté hundido/sucio).

#### Caso n.º 10 (Piloto con estación — Cabezal `Marcado 8`)
- **Fecha:** 2026-11-30
- **Marca y modelo de la impresora:** Epson EcoTank L3110
- **Marca y modelo del cabezal:** Epson FA04000 (`Marcado 8`, aún con tinta)
- **Síntoma reportado por el cliente:** `[COMPLETAR TALLER: ej. Cabezal retirado con tinta para verificación]`
- **Hora de inicio del diagnóstico:** `[COMPLETAR TALLER: ej. 17:55]`
- **Hora de fin del diagnóstico:** `[COMPLETAR TALLER: ej. 17:56 (~1 min)]`
- **Tiempo de espera entre pruebas (si hubo):** 0 min
- **Número de pruebas repetidas:** 0 (3 lecturas consecutivas en el mismo ciclo)
- **Número de desmontajes:** 1
- **Lecturas de voltaje por pin (mV):** `GND:5/5 | P5..P10:3124, P11:2981 (min 2911), P12..P18:3124, P19:614 (min 592), P20:696 (min 644), P21:2986, P2I20:142, P2D20:3124, P2I19:142, P2D19:3124, P2IG:142, P2DG:3124`
- **Diagnóstico final (tipo de avería):** SANO / RECUPERABLE (en observación) — Caída puntual en `P20` a `644 mV` (`-45.2 mV`) y `P11` a `2911 mV` (`-68.9 mV`) en la 3.ª muestra por posible humedad/tinta residual o contacto intermitente.
- **¿Hubo incidencia o daño? ¿Cuál?:** No.
- **Fecha en que se comunicó el diagnóstico al cliente:** `[COMPLETAR TALLER]`
- **Técnico que atendió:** `[COMPLETAR TALLER]`
- **Observaciones:** Motivó la calibración `v2.3` para mostrar en OLED cualquier desviación `>= 40 mV` y distinguir la tolerancia fina (`±8 mV` sano, `9–15 mV` recuperable, `>15 mV` peligro).

---

## LO QUE SIGUE PENDIENTE DEL TALLER / ADMINISTRATIVO (No sale del probador)

1. **Sección 1 — Línea base (proceso actual antes de usar la estación):**
   - 10 casos históricos de diagnóstico manual (Tabla 3, 4.1) con hora inicio/fin, pruebas repetidas, desmontajes, incidencias, equipos por semana y horas del técnico.
   - Lista de marcas y modelos de cabezal más frecuentes en ECOLORS (4.1).
   - Foto/archivo de mapa del proceso, diagrama de Ishikawa y 5 porqués (4.1).
   - Acta de revisión del protocolo firmada por el técnico o la empresa (Tabla 5).
2. **Sección 2 — Evidencia física y costos:**
   - Fotos del prototipo Ver.0 y Ver.1 (4.2).
   - Precios / facturas reales de cada componente, horas invertidas por Edgar y Rodolfo, y avance/gasto semanal para calcular **SPI y CPI** (4.4, Tabla 5).
3. **Sección 4 — Cierre:**
   - Acta, correo o carta de socialización con ECOLORS (Tabla 5).
   - Revisión final y firma de aval del tutor William Londoño.

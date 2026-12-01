# Contexto Maestro para la IA / Redacción del Informe Final (Caso Aplicado)

> **LEE ESTE ARCHIVO PRIMERO.** Resume todo el proyecto, el contexto operativo confirmado con **ECOLORS Impresoras**, la evolución del hardware/PCB/firmware, las mediciones reales levantadas y los lineamientos estrictos de la **Universidad de Ibagué** para redactar el **Reporte del Caso Aplicado**.

---

## 1. Datos Generales del Proyecto y Lineamientos de Formato

- **Institución / Programa:** Universidad de Ibagué — Maestría en Gestión Industrial (MGI) · 5ta Opción de Grado – Ciclo-terminal (*Reporte del Caso Aplicado*).
- **Título de trabajo:** *Estación modular de diagnóstico rápido de cabezales – ECOLORS Impresoras*
- **Proponentes:** **Edgar Felipe Reinoso Batanelo** y **Rodolfo Esteban Gutierrez Aragon** *(completar código académico y C.C. según documento oficial)*.
- **Tutor:** **William Londoño** *(completar afiliación/correo en portada)*.
- **Empresa / Sector:** **ECOLORS Impresoras** (servicio técnico y mantenimiento de impresoras de inyección de tinta).

### Reglas Obligatorias de `Plantilla_Reporte_CA_Unibague.pdf`
1. **Extensión y formato:** papel **carta**, letra **Times New Roman 11**, márgenes **2,5 cm** en todos los extremos, interlineado **1,15 o 1,50**, máximo **15 páginas**, entrega final en **PDF**.
2. **Estructura mínima exigida:**
   - Introducción (planteamiento del problema y justificación)
   - Marco de referencia (conceptual, teórico, empírico / estado del arte, legal)
   - Aspectos metodológicos
   - Presentación y discusión de resultados
   - Conclusiones y recomendaciones
   - Referencias bibliográficas
3. **Estilo de texto, tablas y figuras:**
   - Numeración arábiga solo hasta 2.º nivel; viñetas para incisos.
   - Mayúsculas solo al inicio de párrafo, títulos, nombres propios (`ECOLORS`, `Epson`) y referencias a `Tabla 1`, `Figura 1`, etc. Negrilla únicamente en títulos de 1.º, 2.º o 3.er nivel.
   - Toda `Tabla` y `Figura` debe **llamarse dentro del texto**, llevar título centrado **arriba** (en Times 11) y fuente **abajo** si no es propia.
   - Uso del **Sistema Internacional de unidades** (`mV`, `kΩ`, `mm`, `min`, `s`, `V`, `mA`), cifras alineadas a la derecha con igual número de decimales y textos a la izquierda.
4. **Referencias bibliográficas (CRÍTICO para aval):**
   - Estilo **APA (7.ª edición)** o **IEEE** de forma consistente en todo el documento.
   - **Mínimo 10 citas de referencia científica** publicadas en **revistas indexadas**, preferiblemente **en idioma inglés** y con antigüedad **no mayor a 10 años** (2016–2026). *(En la carpeta actual aún faltan estas 10 referencias científicas indexadas; la IA que redacte el informe debe buscarlas y verificarlas con DOI/URL real).*

---

## 2. Impacto Operativo Confirmado por el Dueño de ECOLORS (Antes vs. Después)

Dato directo reportado por el dueño de **ECOLORS Impresoras**:
- **Proceso actual (Línea base sin estación):** el diagnóstico de un cabezal tarda **8 días** antes de poder llegar a probarse en máquina (debido a la cola de recepción, desmontaje completo y disponibilidad de equipo de prueba).
- **Proceso nuevo (con la estación modular ESP32):** cuando el cliente llega con la impresora apagada y se conecta el dispositivo, el diagnóstico se realiza **en presencia del cliente en solo ~15 minutos** (acceso al flex, lectura eléctrica en segundos y veredicto inmediato por semáforo LED/OLED).
- **Valor estratégico para ECOLORS:**
  1. Reducción del tiempo de respuesta al cliente de **8 días → 15 minutos** (~99,87 % menos tiempo de espera).
  2. **Generación de credibilidad y transparencia** frente al cliente al mostrarle en vivo en pantalla OLED el estado eléctrico de su cabezal.
  3. **Protección de placas madre del taller:** evita montar cabezales con cortos ocultos (como fugas `P2 ↔ P20`) que queman los transistores de potencia (`~42 V`).
  4. **Rescate de cabezales recuperables:** evita descartar cabezales eléctricamente sanos que solo están obstruidos por tinta seca y pueden recuperarse con lavado ultrasónico.

---

## 3. Resumen Técnico de Hardware, PCB y Evolución del Firmware

### 3.1 Arquitectura Hardware (`Ver.0 → Ver.1`)
- **MCU:** ESP32 DevKit-C (30 pines, USB-Serial CH340).
- **Conector FFC:** 21 pines, paso `1,0 mm` (`HDGC 1.0K-FX-21PWB` / LCSC `C2914080`), cable flex de cabezal **Epson L3110 / FA04000**.
- **Pantalla:** OLED 0,96" I2C SSD1306 (`GM009605 v4.3`, dir. `0x3C`, `VCC` a `5 V / VIN`, `SDA = GPIO 21`, `SCL = GPIO 22`).
- **Semáforo LED:** 1× WS2812B (`DIN = GPIO 15`, `5 V`, `GND`) — Azul: esperando flex · Verde: sano · Amarillo: recuperable · Rojo: peligro / no recuperable.
- **Circuito de medición (`R1` y `R2`):**
  - `R1 = 3,3 kΩ` entre `3V3` y `GPIO 34 (D34 / Pin 1)` para medir caída de tensión contra `P5..P21`.
  - `R2 = 3,3 kΩ` entre `GPIO 5 (D5, cable negro)` y `GPIO 35 (D35, cable café / Pin 2)` (modificación `v2.1` que libera `P16` manteniendo `5/5` tierras en `P5, P7, P12, P14, P18` y limita la corriente a `≤ 1 mA` para medir `P2` en directa e inversa contra `P20`, `P19` y `GND`).
- **Diseño PCB CNC (`66 × 94 mm`, baquela `7 × 10 cm`):** los archivos de fabricación y planos están en `anexos_y_plantillas/Gerber_probador_l3110_cnc_2026-11-26.zip` y `PCB_probador_l3110_cnc_2026-11-26.pdf` (Top copper, Bottom copper y Drill map).

### 3.2 Evolución de Pruebas y Calibración (`v2.0 → v2.1 → v2.2 → v2.3`)
1. **`Ver.0 → Ver.1 (v2.0)`:** paso de OLED a `5 V`, exclusión de pines `INPUT_ONLY` (`GPIO 35, 36, 39`), corte de pistas residuales en conector FFC reciclado (eliminando lecturas fantasma de `~142 mV`), desconexión de `D12` al flashear (`115200 baud`), y detección por tierras del cabezal.
2. **`v2.0 → v2.1` (hallazgos de laboratorio con cabezales reales):**
   - **Hallazgo 1 (cabezales nuevos vs. usados):** un cabezal nuevo perfecto (`j`, `A`) marca `3124 mV` (alta impedancia sin fuga) en `P8, P9, P10, P13, P15, P17`, mientras un usado funcional (`js`) marca `2326–2655 mV`. Se ajustó la lógica para validar ambos perfiles como `SANO`.
   - **Hallazgo 2 (falla inversa `P2 ↔ P20`):** el cabezal `rev` (proveniente de una placa madre que quemó transistores) marcaba `P19: 620 mV` y `P20: 689 mV` normales contra `P1`, pero en multímetro daba `550` en directa y **continuidad en inversa** (punta roja en `P20`, negra en `P2`). Con el mod `D5 + R2 → D35`, **`v2.1` lo detectó de inmediato en ROJO (`P2I20 = 2639 mV` vs. `142 mV` en todos los sanos)**.
3. **`v2.1 → v2.2 → v2.3` (estabilización y tolerancia fina):**
   - Promedio de **`16` muestras ADC** por pin (redujo el ruido de `±14 mV` a `±1 mV`, validado con `Marcado 6`: `P19 = 622–623 mV`, `P20 = 690–691 mV`).
   - Calibración con los 3 cabezales sanos confirmados (`J`, `JS`, `A`): promedio **`P19 = 616,0 mV`**, **`P20 = 689,2 mV`**, `P11 = 2979,9 mV`, `P21 = 2982,6 mV`.
   - Criterio fino en `v2.3` para `P19/P20`: `SANO ≤ 8 mV`, `RECUPERABLE 9–15 mV`, `PELIGRO > 15 mV` (ej. caída puntual de `-45 mV` en `Marcado 8`), y alerta directa en pantalla OLED para cualquier parámetro desviado `≥ 40 mV`.

---

## 4. Resultados Reales Levantados (Resumen para Tablas)

- **Serie `v2.1` (13 cabezales medidos por Serial `115200 baud`, en `mediciones_ecolors_v2_1.csv`):**
  - **3 sanos confirmados (`J`, `A` nuevos + `JS` funcional usado):** todos clasificados `SANO`, `P2I20 = 142 mV`, `P2D20 = 3124 mV`.
  - **2 dañados eléctricos (`Dañado #1` y `rev`):** ambos clasificados `PELIGRO` (`Dañado #1` por fuga `P12` `2846 mV` y `P19/P20` abiertos `2399/3124 mV`; `rev` por `P2I20 = 2639 mV`).
  - **8 cabezales de lote del taller (`Marcado 1..7` de paquete "dañado" + `Marcado 8` con tinta):**
    - `Marcado 1..6` (6 de 7 del paquete): **eléctricamente sanos** (a `< ±9 mV` del promedio `{J, JS, A}` en `P19/P20`), por lo que son candidatos a **recuperación por ultrasonido** en lugar de descarte.
    - `Marcado 7`: **`PELIGRO`** (`P20` abierto en `3124 mV`, `+2434,8 mV` sobre sano).
    - `Marcado 8` (con tinta): osciló entre `SANO` y `RECUPERABLE` por caída puntual en la 3.ª muestra (`P20 = 644 mV`, `-45,2 mV` y `P11 = 2911 mV`, `-68,9 mV`).
- **Serie previa `v2.0` (4 cabezales, en `mediciones_ecolors.csv`):** incluye un cabezal adicional **dañado por continuidad en Pin 21** que disparó `PELIGRO` (`P5–P18` en `1998–2282 mV`, `P19: 2958 mV`, `P20: 2935 mV`).

---

## 5. Mapa de Archivos en Esta Carpeta (`entrega_informe_ecolors`)

| Archivo | Para qué sirve |
|---|---|
| `CONTEXTO_PARA_IA_INFORME.md` | **Este archivo.** Contexto maestro y reglas de formato para la IA que redacta el informe |
| `REPORTE_LLENADO_ECOLORS.md` | Secciones 2 y 3 ya redactadas + Manual de uso + 10 casos piloto en formato del Anexo |
| `COMPLEMENTO_SECCIONES_1_2_4.md` | Mapa de proceso, Ishikawa (6M), 5 Porqués, distancia `J/JS/A`, plantillas Tabla 3 / Costos / SPI-CPI, pies de foto y Actas |
| `PREGUNTAS_DUENO_ECOLORS.md` | Preguntas cortas para completar con el dueño/técnico de ECOLORS (Línea base de 8 días, 10 casos previos, costos, actas) |
| `QUE_FALTA_PARA_COMPLETAR.md` | Checklist numerado (1 al 16) de lo que falta por completar |
| `TABLA_MEDICIONES_ECOLORS.md` | Tabla resumen legible de las series `v2.1` y `v2.0` |
| `mediciones_ecolors_v2_1.csv` / `mediciones_ecolors.csv` | Datos crudos por pin en CSV para Excel y gráficas |
| `probador_epson_l3110_v2_3.ino` / `NOTAS_MOD_P2.md` | Firmware final calibrado (`v2.3`) y notas del mod `D5 + R2 → D35` |
| `anexos_y_plantillas/` | `Gerber_probador_l3110_cnc_2026-11-26.zip`, `PCB_probador_l3110_cnc_2026-11-26.pdf`, `Plantilla_Propuesta_CA_Unibague.pdf`, `Plantilla_Reporte_CA_Unibague.pdf` |

> **Nota para el compañero:** en el envío del usuario venían las plantillas en blanco de la Universidad de Ibagué (`Plantilla_Propuesta_CA_Unibague.pdf` y `Plantilla_Reporte_CA_Unibague.pdf`). Si tienen el documento ya redactado de la **entrega anterior (Propuesta CA ya llena)** con sus títulos, objetivos aprobados, códigos estudiantiles y bibliografía previa, súbanlo también a esta carpeta para mantener coherencia 100 % con los objetivos aprobados.

# Contexto Maestro para la IA / Redacción del Informe Final (Caso Aplicado)

> **LEE ESTE ARCHIVO PRIMERO.** Resume todo el proyecto, el contexto operativo confirmado con **ECOLORS Impresoras**, la evolución del hardware/PCB/firmware, las mediciones reales levantadas y los lineamientos estrictos de la **Universidad de Ibagué** para redactar el **Reporte del Caso Aplicado**.

---

## 1. Datos Generales de la Propuesta Avalada y Lineamientos de Formato

- **Institución / Programa:** Universidad de Ibagué — Maestría en Gestión Industrial (MGI) · 5ta Opción de Grado – Ciclo Coterminal (*Reporte del Caso Aplicado*).
- **Título oficial aprobado:** *Estación modular de diagnóstico rápido de cabezales para equipos de impresión en ECOLORS Impresoras*
- **Proponentes:**
  - **Edgar Felipe Reinoso Batanelo**, código `2420171034`, C.C. `1006116556`
  - **Rodolfo Esteban Gutierrez Aragon**, código `2520221060`, C.C. `1104936923`
- **Tutor:** Profesor **William Londoño**, Ingeniería Electrónica, `william.londono@unibague.edu.co` *(Propuesta avalada y firmada en `anexos_y_plantillas/Propuesta_Avalada_CA_ECOLORS.pdf`)*.
- **Área(s) de aplicación:** Gestión de operaciones y estandarización de procesos de servicio técnico; Diagnóstico y mantenimiento de equipos de impresión.
- **Empresa / Sector:** **ECOLORS Impresoras** (Sector servicios: mantenimiento y reparación de impresoras).
- **Palabras clave:** diagnóstico de fallas; cabezales de impresión; estación de pruebas.

### Objetivos Aprobados en la Propuesta (Respetar Exactos en el Informe)
- **Objetivo General:** Diseñar e implementar una estación modular de diagnóstico rápido de cabezales de impresión en ECOLORS Impresoras, a partir del diagnóstico del proceso actual, para reducir el tiempo de diagnóstico de fallas sin comprometer la seguridad de los equipos.
- **Objetivo Específico A:** Caracterizar el proceso actual de diagnóstico de cabezales mediante una línea base de tiempos, repeticiones e incidencias, y definir con ella los requerimientos de la estación y un protocolo estandarizado de pruebas.
- **Objetivo Específico B:** Diseñar y construir un prototipo funcional de la estación modular para los cabezales priorizados, que cumpla los requerimientos técnicos y de seguridad definidos.
- **Objetivo Específico C:** Validar el funcionamiento de la estación y su protocolo mediante pruebas en banco y una prueba piloto, comparando el tiempo de diagnóstico, la repetición de pruebas y las incidencias frente a la línea base.

### Metas del Marco Lógico (Tabla 2 de la Propuesta Avalada)
- **Fin:** Reducción de la mediana del tiempo de diagnóstico `≥ 30 %` frente a la línea base; `0` incidencias.
- **Objetivo A:** `≥ 10` casos en línea base y protocolo aprobado; `100 %` entregables.
- **Objetivo B:** `Ver.0` (sem. 1), `Ver.1` al `100 %` (sem. 3), montaje con `SPI ≥ 0,90`.
- **Objetivo C:** Concordancia en banco `≥ 90 %`; menor repetición de pruebas que en línea base; piloto e informe final con acta de socialización.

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
4. **Referencias bibliográficas (YA CUBIERTAS EN LA PROPUESTA AVALADA):**
   - Estilo **APA (7.ª edición)** o **IEEE** consistente en todo el documento.
   - **Mínimo 10 citas científicas** publicadas en revistas indexadas en inglés ≤ 10 años. **La Propuesta Avalada ya incluye 17 referencias APA completas y verificadas** (Wang et al., 2020; Esteban et al., 2017; Carvalho et al., 2023; Hill et al., 2018; Gijo et al., 2019; Arlinghaus & Knizkov, 2020; Antosz et al., 2022; Ballesteros-Pérez et al., 2019; Bonvoisin et al., 2016; Cai et al., 2017; Camburn et al., 2017; Hoath, 2016; Lohse, 2022; Kumar et al., 2013; EN 13306:2017; Ortegón et al., 2005; INNPULSA & Swisscontact, 2017). Úsalas y cítalas en el informe final.

---

## 2. Impacto Operativo Confirmado por el Dueño de ECOLORS (Antes vs. Después)

- **Tabla 1 de la Propuesta Avalada (situación general reportada inicialmente):** tiempo de diagnóstico `≈ 4 días`, tiempo de reparación `≈ 8 días`, tiempo total de atención `≈ 12 días`, capacidad máxima de recepción `20 equipos/semana`.
- **Dato operativo específico para cabezales confirmado por el dueño de ECOLORS (30 nov 2026):**
  - **Línea base antes de llegar a máquina:** un cabezal tarda hasta **8 días** antes de poder probarse en máquina (cola de recepción, desmontaje completo y espera de equipo de prueba).
  - **Proceso nuevo con la estación modular ESP32:** cuando el cliente llega con la impresora apagada y se conecta el dispositivo, el diagnóstico se realiza **en presencia del cliente en solo ~15 minutos** (acceso al flex, lectura eléctrica en segundos y veredicto inmediato por semáforo LED/OLED).
- **Valor estratégico para ECOLORS (cumple ampliamente la meta `≥ 30 %` de reducción):**
  1. Reducción del tiempo de espera/diagnóstico frente al cliente de **4 a 8 días → 15 minutos**.
  2. **Generación de credibilidad y transparencia** frente al cliente al mostrarle en vivo en pantalla OLED el estado eléctrico de su cabezal.
  3. **Protección de placas madre del taller:** evita montar cabezales con cortos ocultos (como fugas `P2 ↔ P20`) que queman los transistores de potencia (`~42 V`).
  4. **Rescate de cabezales recuperables:** evita descartar cabezales eléctricamente sanos (`Marcado 1..6`) que solo están obstruidos por tinta seca y pueden recuperarse con lavado ultrasónico.

### Contraste Técnico Importante para Discusión de Resultados (Propuesta vs. Banco Real)
- En la **Fase 4 de la Propuesta** se planteó como hipótesis inicial una caída esperada en dos pines de **`880 mV` y `1200 mV`**.
- Al construir y probar en banco real con ESP32 + `R1 = 3,3 kΩ` sobre cabezales sanos confirmados (`J`, `JS`, `A`), se determinó empíricamente que los dos pines principales (`P19` y `P20`) marcan **`616 mV`** y **`689 mV`** (no `880/1200 mV`), que los cabezales usados funcionales (`JS`) presentan caídas naturales en `P8–P17` (`2326–2655 mV`) mientras los nuevos (`J`, `A`) miden `3124 mV`, y que además era indispensable añadir la prueba en inversa en **`P2` (`D5 + R2 → D35`)** para detectar cortocircuitos como `P2 ↔ P20` (`rev`). Documentar este ajuste empírico entre la hipótesis de la Propuesta y la calibración real en banco fortalece la sección de **Resultados y Discusión** (prototipado iterativo según Camburn et al., 2017).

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
| `ESQUEMATICOS_Y_EVOLUCION_HARDWARE.md` | Esquemáticos y tablas de conexión de las 4 versiones (V1 placa directa, V2 4 pines en flex, V3 21 pines 1R, V4 21 pines 2R inversa) + PCB CNC Gerber final |
| `anexos_y_plantillas/` | `Propuesta_Avalada_CA_ECOLORS.pdf` (entrega anterior firmada con 17 refs APA), `Gerber_probador_l3110_cnc_2026-11-26.zip`, `PCB_probador_l3110_cnc_2026-11-26.pdf`, `Plantilla_Propuesta_CA_Unibague.pdf`, `Plantilla_Reporte_CA_Unibague.pdf` |

> **Nota para la IA del compañero:** lee `anexos_y_plantillas/Propuesta_Avalada_CA_ECOLORS.pdf` para extraer textualmente el marco teórico, las 17 referencias APA, la matriz de marco lógico (Tabla 2) y el cronograma de 8 semanas (Tabla 3), y cruza todo con las mediciones reales de `REPORTE_LLENADO_ECOLORS.md` y `COMPLEMENTO_SECCIONES_1_2_4.md`.

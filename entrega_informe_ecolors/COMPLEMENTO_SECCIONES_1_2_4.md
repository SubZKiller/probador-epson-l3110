# Complemento Listo para Pegar — Secciones 1, 2, 3 y 4 (ECOLORS Impresoras)

> **Proyecto:** Estación modular de diagnóstico rápido de cabezales – ECOLORS Impresoras  
> **Proponentes:** Edgar Felipe Reinoso Batanelo y Rodolfo Esteban Gutierrez Aragon · **Tutor:** William Londoño  
> **Uso de este archivo:** Contiene todo el análisis técnico, diagramas, tablas con fórmulas, pies de foto y borradores de actas listos para completar únicamente los datos propios del taller (`[COMPLETAR ...]`).

---

## 1. SECCIÓN 1 / 4.1 — Análisis del Proceso Actual (Línea Base)

### 1.1 Mapa del Proceso Actual (Diagnóstico Manual sin Estación)
```mermaid
flowchart TD
    A["1. Ingreso de impresora / cabezal al taller"] --> B["2. Desmontaje de carcasa, escáner y cabezal"]
    B --> C["3. Inspección visual rápida del flex y boquillas"]
    C --> D{"¿Daño físico evidente?"}
    D -- "Sí (quemado/roto)" --> E["Descarte directo del cabezal"]
    D -- "No evidente" --> F["4. Prueba a ciegas: montar en impresora de prueba o placa"]
    F --> G{"¿Imprime o enciende normal?"}
    G -- "No enciende / error / quema" --> H["Riesgo de dañar transistores de la placa de prueba"]
    H --> I["Repetición de pruebas / nuevo desmontaje"]
    I --> E
    G -- "Faltan líneas / tapado" --> J["Lavado / ultrasonido y re-montaje en impresora"]
    J --> K["5. Diagnóstico final y comunicación al cliente"]
    E --> K
```

**Cuellos de botella identificados en el proceso actual:**
1. **Dependencia de desmontaje y montaje físico completo** en una impresora funcional para comprobar si el cabezal sirve.
2. **Pruebas a ciegas sin verificación previa de fugas eléctricas** (como cortos en `P2 ↔ P20`, `P21` o `P19/P20`), lo que expone los transistores de potencia de la placa madre a quemarse.
3. **Descarte prematuro de cabezales recuperables** (observado en el lote de pruebas donde 6 de 7 cabezales marcados como "dañados", `Marcado 1` al `6`, estaban eléctricamente sanos y eran candidatos a limpieza por ultrasonido).
4. **Repetición de pruebas y tiempos de espera** entre desmontajes cuando la falla no se distingue claramente entre obstrucción de tinta y avería electrónica.

---

### 1.2 Diagrama de Ishikawa (Espina de Pescado)
**Problema central:** *Alto tiempo de diagnóstico, riesgo de daño a placas madre y descarte impreciso de cabezales en el proceso manual actual.*

```mermaid
flowchart LR
    M1["Método<br/>- Prueba por ensayo y error en impresora<br/>- Sin protocolo estandarizado de pines<br/>- Desmontajes repetidos"] --> P["Diagnóstico lento y riesgoso<br/>de cabezales en ECOLORS"]
    M2["Medición<br/>- Sin lectura cuantitativa en mV por pin<br/>- Uso esporádico de multímetro sin tabla nominal<br/>- No se miden fugas en inversa"] --> P
    M3["Máquinas / Equipos<br/>- Se usa impresora completa como probador<br/>- Exposición de transistores de placa a 42 V"] --> P
    M4["Materiales<br/>- Cables flex FFC delicados (paso 1.0 mm)<br/>- Residuos de tinta o humedad en pines<br/>- Lotes mezclados (tapados vs quemados)"] --> P
    M5["Mano de Obra<br/>- Dependencia de experiencia individual<br/>- Fatiga por re-montajes repetitivos"] --> P
    M6["Entorno / Gestión<br/>- Acumulación de equipos en cola<br/>- Demora en respuesta al cliente"] --> P
```

*(Si en Word prefieres tabla en lugar de diagrama, usa esta matriz equivalente):*

| Categoría (6M) | Causas identificadas en el proceso actual |
|---|---|
| **Método** | Diagnóstico por ensayo y error montando el cabezal en impresora; ausencia de prueba eléctrica previa estandarizada; repetición de desmontajes. |
| **Medición** | Falta de lectura cuantitativa en `mV` por pin; sin rangos de referencia sano/recuperable/peligro; omisión de pruebas en polaridad inversa. |
| **Máquinas / Equipos** | Uso de impresoras completas y sus placas madre para probar cabezales de estado desconocido, exponiendo los transistores de potencia (`~42 V`). |
| **Materiales** | Conectores/flex FFC sensibles al desgaste por múltiples inserciones; mezcla en taller de cabezales simplemente tapados con cabezales en corto. |
| **Mano de Obra** | Diagnóstico dependiente de la pericia del técnico de turno y sobrecarga por pruebas repetidas. |
| **Entorno / Gestión** | Tiempos muertos entre limpiezas y pruebas que retrasan la entrega del diagnóstico al cliente. |

---

### 1.3 Análisis de los 5 Porqués
1. **¿Por qué se tarda tanto el diagnóstico y existe riesgo de dañar equipos durante la revisión de cabezales?**  
   Porque para verificar si un cabezal funciona, suele montarse en una impresora funcional o probarse de forma manual sin un filtro eléctrico previo completo.
2. **¿Por qué se realiza el montaje directo sin un filtro eléctrico completo previo?**  
   Porque en el taller no se contaba con una estación dedicada que verificara rápidamente todos los pines críticos del flex de 21 pines.
3. **¿Por qué no basta con una inspección visual o una medición rápida aislada con multímetro?**  
   Porque un cabezal puede verse físicamente bien (e incluso medir bien en `P19/P20` frente a `P1`) y aun así tener una fuga en otro pin o en polaridad inversa (como `P2 ↔ P20` en el cabezal `rev`), o estar solo tapado y parecer "muerto".
4. **¿Por qué se mezclan cabezales recuperables por ultrasonido con cabezales eléctricamente dañados?**  
   Porque sin mediciones objetivas en `mV` y criterios claros de tolerancia, no hay forma rápida de distinguir un cabezal con circuito sano pero obstruido de uno con línea abierta o fuga interna.
5. **¿Por qué ocurre todo lo anterior de forma recurrente? *(Causa raíz)***  
   Por la **ausencia de una estación modular de diagnóstico rápido estandarizada** (con conector FFC seguro, lectura automática de voltajes/fugas y semáforo claro) integrada al protocolo de ingreso del taller.

---

### 1.4 Lista de marcas y modelos de cabezal frecuentes (4.1)
*(Confirmar y completar frecuencias semanales con el técnico de ECOLORS)*
- **Modelo principal validado en este proyecto:** **Epson `FA04000`** (21 pines FFC, paso `1.0 mm`) — utilizado en impresoras EcoTank como **Epson L3110** *(y verificar con el taller otros modelos atendidos como L3150 / L3210 / L3250 / L1110 / L5190, etc.)*.
- **Otros modelos frecuentes en el taller:** `[COMPLETAR CON TÉCNICO ECOLORS: ej. Epson L805 / L1800, Canon, HP, etc.]`.

---

### 1.5 Plantilla Tabla 3 — 10 Casos de Línea Base + Resumen Semanal (`4.1` y `Tabla 3`)
*(Llenar con 10 casos reales medidos/registrados antes de usar la estación en ECOLORS)*

| Caso n.º | Fecha | Impresora / Cabezal | Síntoma reportado | Hora inicio | Hora fin | Duración (min) | Pruebas repetidas | Desmontajes | ¿Incidencia/daño? | Diagnóstico final | Técnico |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | `[AAAA-MM-DD]` | `[Epson L3110 / FA04000]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[Sí/No - cuál]` | `[...]` | `[...]` |
| 2 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 3 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 4 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 5 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 6 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 7 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 8 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 9 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |
| 10 | `[AAAA-MM-DD]` | `[...]` | `[...]` | `[HH:MM]` | `[HH:MM]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` | `[...]` |

**Indicadores semanales de Línea Base (Tabla 3):**
- **Equipos ingresados y diagnosticados en la semana de referencia:** `[COMPLETAR TALLER]`
- **Horas trabajadas por el técnico en esa semana:** `[COMPLETAR TALLER]`
- **Tiempo promedio manual por diagnóstico:** `[SUMA_DURACION / 10]` min *(vs. **~1 min** con la estación en el piloto)*.

---

## 2. SECCIÓN 2 / 4.2 & 4.4 — Pies de Foto, Presupuesto, Horas y Cálculo SPI/CPI

### 2.1 Guion de Fotos y Pies de Figura (Sección 4.2)
- **Figura 1 (Prototipo Ver.0):** `[PEGAR FOTO VER.0]` — *Montaje inicial en cables/protoboard del probador Epson L3110 antes de correcciones de alimentación OLED a 5 V y aislamiento de pines `INPUT_ONLY`.*
- **Figura 2 (Prototipo Ver.1 con mod `P2`):** `[PEGAR FOTO VER.1]` — *Prototipo funcional actualizado (`v2.1/v2.3`) con ESP32 DevKit-C (30 pines), OLED 0.96", LED WS2812B, conector FFC 21P y resistencia `R2` de `3.3 kΩ` entre `D5` y `D35`.*
- **Figura 3 (Validación en operación):** `[PEGAR FOTO OLED VERDE / ROJO]` — *Lectura directa en pantalla OLED mostrando diagnóstico en tiempo real y valores `mV` por pin.*

### 2.2 Plantilla de Costos de Materiales y Mano de Obra (Sección 4.4)
| Ítem | Cantidad | Valor unitario (`COP`) | Subtotal (`COP`) | Soporte |
|---|---:|---:|---:|---|
| ESP32 DevKit-C (30 pines) | 1 | `54.000` | `54.000` | Dato real confirmado |
| Pantalla OLED 0.96" I2C SSD1306 | 1 | `22.000` | `22.000` | Dato real confirmado |
| Cables jumper (paquetes × 10 u.) | 6 (`60 u.`) | `4.000` | `24.000` | Dato real confirmado |
| Baquela doble cara | 1 | `3.000` | `3.000` | Dato real confirmado |
| Quemado y perforado de la baquela (PCB CNC) | 1 | `100.000` | `100.000` | Dato real confirmado |
| LED RGB WS2812B (módulo/píxel) | 1 | `[PRECIO_LED]` | `= 1 * PRECIO_LED` | `[Factura/Cotización]` |
| Conector FFC 21 pines paso `1.0 mm` | 1 | `[PRECIO_FFC o 0]` | `= 1 * PRECIO_FFC` | `[Reciclado / Factura]` |
| Resistencias `3.3 kΩ` (1/4 W) | 2 | `[PRECIO_RES]` | `= 2 * PRECIO_RES` | `[Factura/Cotización]` |
| Kit portátil *(Li-Po + TP4056 + switch, si aplica)* | 1 | `[PRECIO_BAT o 0]` | `= PRECIO_BAT` | `[Factura / N/A]` |
| **Subtotal confirmado hasta ahora** | — | — | **`203.000 COP`** | *(Faltan LED, FFC y R1/R2 si no fueron reciclados/incluidos)* |
| **Total Materiales (`C_mat`)** | — | — | **`= 203.000 + faltantes`** | — |

**Horas de montaje y desarrollo por proponente (Sección 4.4):**
- **Edgar Felipe Reinoso Batanelo:** `[HORAS_EDGAR]` h × `[TARIFA_HORA]` = `[COSTO_EDGAR]`
- **Rodolfo Esteban Gutierrez Aragon:** `[HORAS_RODOLFO]` h × `[TARIFA_HORA]` = `[COSTO_RODOLFO]`
- **Costo total real del proyecto (`AC_total`):** `C_mat + COSTO_EDGAR + COSTO_RODOLFO`

### 2.3 Plantilla Semanal para Indicadores de Valor Ganado (`SPI` y `CPI` — 4.4 y Tabla 5)
> **Fórmulas:**  
> - **Valor Planeado (`PV`):** `% Avance planeado acumulado × Presupuesto Total (BAC)`  
> - **Valor Ganado (`EV`):** `% Avance real acumulado × Presupuesto Total (BAC)`  
> - **Costo Real (`AC`):** `Gasto real acumulado (materiales + horas)`  
> - **`SPI = EV / PV`** (`>= 1.0` a tiempo / adelantado; `< 1.0` retrasado)  
> - **`CPI = EV / AC`** (`>= 1.0` dentro o bajo presupuesto; `< 1.0` sobrecosto)

| Semana | Actividades clave | % Avance Planeado | % Avance Real | `PV` acumulado | `EV` acumulado | `AC` acumulado | `SPI (EV/PV)` | `CPI (EV/AC)` |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| Sem 1 | Levantamiento línea base y diseño | `[...%]` | `[...%]` | `[...]` | `[...]` | `[...]` | `=EV/PV` | `=EV/AC` |
| Sem 2 | Compra materiales y montaje Ver.0 | `[...%]` | `[...%]` | `[...]` | `[...]` | `[...]` | `=EV/PV` | `=EV/AC` |
| Sem 3 | Depuración Ver.1 (`v2.0→v2.3`) y calibración | `[...%]` | `[...%]` | `[...]` | `[...]` | `[...]` | `=EV/PV` | `=EV/AC` |
| Sem 4 | Piloto (10 casos), socialización y cierre | `100%` | `[...%]` | `BAC` | `[...]` | `[...]` | `=EV/PV` | `=EV/AC` |

---

## 3. SECCIÓN 3 / 4.2 — Distancia de Calibración (`{J, JS, A}` vs. `Marcado 1–8`)

Promedio sano calculado de los 3 cabezales de referencia confirmados (**`J`**, **`JS`** y **`A`**):
- **`P19` = `616.0 mV`** · **`P20` = `689.2 mV`** · **`P11` = `2979.9 mV`** · **`P21` = `2982.6 mV`**

| Cabezal | Δ `P19` (vs `616.0`) | Δ `P20` (vs `689.2`) | Δ `P11` (vs `2979.9`) | Δ `P21` (vs `2982.6`) | Interpretación |
|---|---:|---:|---:|---:|---|
| **Marcado 1** | `+2.3 mV` | `+0.5 mV` | `+0.4 mV` | `-12.3 mV` | Idéntico al perfil sano `J/A` (`< 0.5%` en `19/20`) |
| **Marcado 2** | `+5.3 mV` | `+1.8 mV` | `+2.4 mV` | `+8.1 mV` | Idéntico al perfil sano `J/A` (`< 0.9%` en `19/20`) |
| **Marcado 3** | `+7.0 mV` | `+1.8 mV` | `+2.7 mV` | `+4.4 mV` | Muy cerca (`< 1.2%`; 1 lectura aislada `P15=3070 mV`) |
| **Marcado 4** | `+4.8 mV` | `+2.8 mV` | `+9.1 mV` | `-0.9 mV` | Muy cerca (`< 0.8%`; 1 pico aislado `P2DG=2951 mV`) |
| **Marcado 5** | `-2.7 mV` | `+8.5 mV` | `-4.9 mV` | `+9.7 mV` | Muy cerca (`< 1.3%`; mínimo `P19=595 mV` igual que `J`) |
| **Marcado 6** | `+2.2 mV` | `-1.4 mV` | `-9.2 mV` | `+46.6 mV` | Muy cerca (`< 0.4%` en `19/20`; en `v2.2`: `P19=+6.8`, `P20=+1.1 mV`) |
| **Marcado 7** | `+6.7 mV` | **`+2434.8 mV`** | `+144.1 mV` | `+141.4 mV` | Falla abierta en `P20` (`3124 mV`, `+353%`) |
| **Marcado 8** | `-9.3 mV` | `-12.5 mV` | `-13.9 mV` | `+11.7 mV` | Caída puntual en 3.ª muestra (`P20=644 mV`, `-45.2 mV`) |

---

## 4. SECCIÓN 4 — Borradores de Actas y Aval (Tabla 5 y Página Final)

### 4.1 Borrador: Acta de Revisión del Protocolo de Diagnóstico (Tabla 5)
> **ACTA DE REVISIÓN DEL PROTOCOLO DE DIAGNÓSTICO DE CABEZALES**  
> **Empresa:** ECOLORS Impresoras · **Fecha:** `[DD/MM/2026]`  
> **Participantes:** `[Nombre del técnico / responsable de ECOLORS]`, Edgar Felipe Reinoso Batanelo y Rodolfo Esteban Gutierrez Aragon.  
>
> **Objeto:** Revisar y validar el protocolo estandarizado de diagnóstico rápido para cabezales de impresión **Epson L3110 / FA04000** mediante la estación modular basada en ESP32, comparando sus pasos de inspección visual, conexión del flex de 21 pines, lectura de voltajes (`mV`), criterios de clasificación por color (`Verde = Sano`, `Amarillo = Recuperable`, `Rojo = Peligro / No recuperable`) y precauciones de seguridad frente al proceso manual previo.  
>
> **Acuerdos / Observaciones del taller:**  
> 1. Se aprueba el uso de la estación como filtro eléctrico previo antes de montar cualquier cabezal en una impresora funcional o placa madre.  
> 2. `[Agregar observación del técnico de ECOLORS, si hubo]`.  
>
> **Firmas:**  
> - Por ECOLORS Impresoras: ___________________________ C.C. _______________  
> - Proponentes: ___________________________ / ___________________________

---

### 4.2 Borrador: Acta / Carta de Socialización de Resultados con ECOLORS (Tabla 5)
> **ACTA DE SOCIALIZACIÓN DE RESULTADOS DEL CASO APLICADO**  
> **Empresa:** ECOLORS Impresoras · **Proyecto:** *Estación modular de diagnóstico rápido de cabezales*  
> **Fecha:** `[DD/MM/2026]`  
>
> En la fecha indicada se presentaron a **ECOLORS Impresoras** los resultados obtenidos durante el diseño, montaje y validación piloto de la estación modular de diagnóstico rápido para cabezales **Epson L3110 / FA04000**, incluyendo:  
> 1. La reducción del tiempo de verificación eléctrica a ~1 minuto por cabezal sin requerir montaje completo en impresora.  
> 2. La detección preventiva de fallas eléctricas críticas (como circuitos abiertos en `P20`, fugas a tierra y cortos en polaridad inversa `P2 ↔ P20` responsables de dañar transistores de placa madre).  
> 3. La identificación de cabezales eléctricamente sanos dentro de lotes previamente descartados, permitiendo priorizarlos para recuperación mediante lavado ultrasónico.  
> 4. La entrega del manual de uso y recomendaciones operativas al personal del taller.  
>
> **Recibido a satisfacción por ECOLORS Impresoras:**  
> Nombre y cargo: ___________________________ · Firma: ___________________________  
>
> **Proponentes:** Edgar Felipe Reinoso Batanelo · Rodolfo Esteban Gutierrez Aragon

---

### 4.3 Bloque de Aval del Tutor (Página Final)
> **AVAL DEL TUTOR**  
> Revisado el informe final del Caso Aplicado *"Estación modular de diagnóstico rápido de cabezales – ECOLORS Impresoras"* presentado por **Edgar Felipe Reinoso Batanelo** y **Rodolfo Esteban Gutierrez Aragon**.  
>
> **Tutor:** William Londoño  
> **Firma:** ___________________________  
> **Fecha:** `[DD/MM/2026]`

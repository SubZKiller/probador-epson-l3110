# Lista Numerada de lo que Falta para Completar el Informe — ECOLORS

Esta carpeta (`entrega_informe_ecolors`) reúne todo lo ya diligenciado de **Estación/Montaje (Sección 2)**, **Validación (Sección 3)** y **10 Casos del Piloto (Sección 4)** con datos reales medidos el **30 de noviembre de 2026**.

## Qué YA está listo en esta carpeta (no repetir)
- **`CONTEXTO_PARA_IA_INFORME.md`**: **ARCHIVO PRINCIPAL PARA LA IA DEL COMPAÑERO.** Resume todo el proyecto, el dato clave de ECOLORS (**8 días → 15 min frente al cliente**, credibilidad), hardware/PCB/firmware `v2.0→v2.3`, mediciones y los lineamientos de formato de la Universidad de Ibagué.
- **`PREGUNTAS_DUENO_ECOLORS.md`**: guía de preguntas cortas para recoger los casos reales, costos y tiempos con el dueño/técnico de ECOLORS.
- **`REPORTE_LLENADO_ECOLORS.md`**:
  - Lista de instrumentos y materiales usados (Sección 4.2 — solo faltan precios).
  - Lista completa de cambios `Ver.0 → Ver.1 → v2.1 → v2.3` (Sección 4.2).
  - Manual de uso completo: conexiones, pasos y precauciones (Anexo).
  - Tabla de los 13 cabezales de estado conocido con lecturas `mV` por pin y veredicto (`v2.1`, más referencia `v2.0`).
  - Los **10 casos de la prueba piloto** en formato del Anexo (solo faltan 3 datos administrativos por caso: síntoma exacto del cliente si aplica, técnico que atendió y fecha de aviso al cliente).
- **`TABLA_MEDICIONES_ECOLORS.md`**, **`mediciones_ecolors_v2_1.csv`** y **`mediciones_ecolors.csv`**: datos completos por pin para gráficas o anexos en Excel.
- **`COMPLEMENTO_SECCIONES_1_2_4.md`**: ya incluye **Mapa del proceso actual**, **Diagrama de Ishikawa (6M)**, **5 Porqués**, **distancia de calibración `{J, JS, A}` vs. `Marcado 1–8`**, **pies de foto**, **plantillas de Tabla 3 y Costos/SPI/CPI** con fórmulas, y **borradores de Actas (Revisión de protocolo, Socialización con ECOLORS y Aval del tutor)**.
- **`probador_epson_l3110_v2_3.ino`** y **`NOTAS_MOD_P2.md`**: código final calibrado (`J, JS, A`, `±8 / 15 mV`, alertas `>= 40 mV`) y esquema del mod `D5 + R2 3.3k → D35`.
- **`anexos_y_plantillas/`**: `Gerber_probador_l3110_cnc_2026-11-26.zip`, `PCB_probador_l3110_cnc_2026-11-26.pdf`, `Plantilla_Propuesta_CA_Unibague.pdf` y `Plantilla_Reporte_CA_Unibague.pdf`.

---

## Qué FALTA por completar (lista numerada)

### 1. Línea base — Proceso actual antes del probador *(Tabla 3 y Sección 4.1)*
1. **10 casos históricos de línea base con el formato del Anexo (MÍNIMO):** registrar 10 diagnósticos hechos con el método anterior (sin la estación) en ECOLORS.
2. **Hora de inicio y fin de cada caso de línea base:** para calcular el tiempo promedio de diagnóstico manual frente al ~1 min con la estación.
3. **Número de pruebas repetidas y de desmontajes por caso** en el proceso manual (Tabla 3).
4. **Incidencias o daños ocurridos en línea base** (`sí/no` y cuál, ej. transistores quemados, flex dañado, pérdida de tiempo).
5. **Cantidad de equipos ingresados y diagnosticados en una semana** en el taller (Tabla 3).
6. **Horas trabajadas por el técnico en esa semana** (Tabla 3).
7. **Lista de marcas y modelos de cabezal más frecuentes** que llegan a ECOLORS (Sección 4.1 — p. ej. Epson L3110/L3150/L3210 `FA04000`, L805, L1800, etc.).
8. **Mapa del proceso, diagrama de Ishikawa y 5 porqués:** adjuntar foto o archivo limpio en Sección 4.1.
9. **Acta de revisión del protocolo firmada** por el técnico o responsable de ECOLORS (Tabla 5).

### 2. Estación, montaje y costos *(Sección 4.2, 4.4 y Tabla 5)*
10. **Fotos del prototipo Ver.0 (MÍNIMO)** y **fotos del Ver.1** (montaje en cables / protoboard / PCB, OLED y LED encendidos) para Sección 4.2.
11. **Precio de cada instrumento y material (MÍNIMO):** completar la columna `[COMPLETAR FACTURA]` en la tabla de `REPORTE_LLENADO_ECOLORS.md` (ESP32, OLED, WS2812B, conector FFC, resistencias, cables/baquela, etc.) y adjuntar cotización o factura en Sección 4.4.
12. **Horas dedicadas al montaje por cada proponente:** horas trabajadas por Edgar Felipe Reinoso Batanelo y Rodolfo Esteban Gutierrez Aragon (Sección 4.4).
13. **Avance y gasto semanal para SPI y CPI:** tabla semanal de avance planeado vs. real y costo presupuestado vs. ejecutado (Sección 4.4 y Tabla 5).

### 3. Validación y Piloto *(Ajustes finales sobre `REPORTE_LLENADO_ECOLORS.md`)*
14. **Completar los campos `[COMPLETAR TALLER]` de los 10 casos piloto:**
    - Confirmar/ajustar horas de inicio/fin si se quiere horario del taller.
    - Escribir el **síntoma exacto** reportado para cada cabezal (si se conoce).
    - Poner el **nombre del técnico que atendió** y la **fecha en que se comunicó el diagnóstico**.
    - *(Opcional: si además se hace limpieza ultrasónica a `Marcado 1..6`, agregar el resultado post-lavado como evidencia extra).*

### 4. Cierre, Bibliografía y Entrega Anterior *(Tabla 5, Referencias y Página final)*
15. **Acta, correo o carta de socialización con ECOLORS** (evidencia de entrega/presentación en el taller — Tabla 5).
16. **Mínimo 10 citas científicas indexadas (APA 7.ª ed. o IEEE):** publicadas en revistas indexadas, preferiblemente en inglés y con antigüedad ≤ 10 años (requisito obligatorio de `Plantilla_Reporte_CA_Unibague.pdf`).
17. **Subir la Propuesta CA ya redactada de la entrega anterior** (los PDFs adjuntados eran las plantillas en blanco; si tienen la versión llena con sus objetivos aprobados y códigos de estudiante, añadirla para coherencia).
18. **Revisión del borrador por el tutor (William Londoño), firma de aval y fecha** en la página final (máximo 15 páginas en Times New Roman 11, PDF).

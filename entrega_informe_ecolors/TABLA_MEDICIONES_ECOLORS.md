# Tabla de Mediciones — Validación Probador Epson L3110 (ECOLORS)

## 1. Serie Principal — Firmware `v2.1` (13 cabezales)
Incluye medición de tierras (`GND: 5/5`), lectura `P5–P21` vs `P1` (sin `P16`), y prueba en inversa/directa de `P2` (`D35` café) vía `R2 = 3.3 kΩ` desde `D5` (negro) contra `P20`, `P19` y `GND`.

| # | Cabezal / Estado real | Veredicto `v2.1` | GND | P8 | P11 | P12 | P19 | P20 | P21 | P2I20 | P2D20 | P2I19 | P2D19 | P2IG | P2DG | Observación |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | Dañado (sin detalle) | **PELIGRO** | 5/5 | 3124 | 3124 | 2846 | 2399 | 3124 | 3124 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Fuga en `P12` (`2838–2856`) y `P19/P20` abiertos (`2117–2399` / `3124`) |
| 2 | `rev` (board quemada; cont. `2↔20`) | **PELIGRO** | 5/5 | 3124 | 2971 | 3124 | 620 | 689 | 2973 | **2639** | **709** | 142 | **664** | **995** | **2275** | `P19/P20` vs `P1` normales, pero `P2I20=2630–2644 mV` detecta fuga `P2↔P20` |
| 3 | `js` (sano funcional de impresora) | **SANO** | 5/5 | 2603 | 2979 | 3124 | 610 | 692 | 2994 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Caídas naturales en `P8,P9(2326),P10(2575),P13(2601),P15(2654),P17(2647)` |
| 4 | `j` (nuevo en perfecto estado) | **SANO** | 5/5 | 3124 | 2977 | 3124 | 613 | 688 | 2974 | 142 | 3124 | 142 | 3124 | 142 | 3124 | `P19:595–623`, `P20:688–695`; parpadeo puntual a `RECUPERABLE` por ruido ADC |
| 5 | `A` (nuevo en perfecto estado) | **SANO** | 5/5 | 3124 | 2973 | 3124 | 617 | 689 | 2959 | 142 | 3124 | 142 | 3124 | 142 | 3124 | `P19:617–634`, `P20:688–691`, `P2I19:142–153`; igual a nuevo `j` |
| 6 | `Marcado 1` (lote dañado / pos. obstruido) | **SANO** | 5/5 | 3124 | 2986 | 3124 | 614 | 689 | 2983 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Eléctricamente sano; candidato a solo obstrucción/ultrasonido |
| 7 | `Marcado 2` (lote dañado / pos. obstruido) | **SANO** | 5/5 | 3124 | 2993 | 3124 | 622 | 692 | 2981 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Eléctricamente sano; candidato a solo obstrucción/ultrasonido |
| 8 | `Marcado 3` (lote dañado / pos. obstruido) | **SANO** | 5/5 | 3124 | 2978 | 3124 | 626 | 688 | 2974 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Eléctricamente sano; candidato a solo obstrucción/ultrasonido |
| 9 | `Marcado 4` (lote dañado / pos. obstruido) | **SANO** | 5/5 | 3124 | 2980 | 3124 | 619 | 689 | 2972 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`P2DG` con un pico puntual `2951`, resto `3124`) |
| 10 | `Marcado 5` (lote dañado / pos. obstruido) | **SANO** | 5/5 | 3124 | 2973 | 3124 | 618 | 702 | 2984 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`P19:595–627`, `P20:695–702`) |
| 11 | `Marcado 6` (lote dañado / pos. obstruido) | **SANO** | 5/5 | 3124 | 2973 | 3124 | 622 | 687 | 2966 | 142 | 3124 | 142 | 3124 | 142 | 3124 | Eléctricamente sano (`P19:613–622`, `P20:687–689`) |
| 12 | `Marcado 7` (lote dañado) | **PELIGRO** | 5/5 | 3124 | 3124 | 3124 | 621 | **3124** | 3124 | 142 | 3124 | 142 | 3124 | 142 | 3124 | `P20` abierto (`3124 mV`); `P19` normal (`620–627 mV`) |
| 13 | `Marcado 8` (aún con tinta) | **SANO / RECUP.** | 5/5 | 3124 | 2981 | 3124 | 614 | 696 | 2986 | 142 | 3124 | 142 | 3124 | 142 | 3124 | 2 muestras `SANO` (`P20:690–696`), 3.ª muestra `RECUPERABLE` (`P20:644 mV`) |

---

## 2. Serie Inicial de Referencia — Firmware `v2.0` (4 cabezales, antes del mod `P2`)
| # | Cabezal / Estado real | Veredicto `v2.0` | GND | P5 | P8 | P11 | P12 | P19 | P20 | P21 | Observación |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | Dañado (continuidad en pin 21) | **PELIGRO** | 6/6 | 2115 | 2282 | 3124 | 1998 | 2958 | 2935 | 3124 | Fuga fuerte `P5–P18` (`1995–2282`) y `P19/P20` abiertos |
| 2 | En mal estado (sin detalle exacto) | RECUPERABLE | 6/6 | 3124 | 3124 | 2994 | 3124 | 622 | 691 | 2992 | Evaluado antes de la prueba `P2` y ajuste `3124` |
| 3 | Sano (referencia usada) | **SANO** | 6/6 | 3124 | 2533 | 2990 | 3124 | 614 | 689 | 2988 | Caídas naturales `P8:2533, P9:2196, P10:2496, P13:2543, P15:2599, P17:2592` |
| 4 | Nuevo en perfecto estado | RECUPERABLE *(falso aviso)* | 6/6 | 3124 | 3124 | 2994 | 3124 | 617 | 689 | 2992 | Motivó la corrección en `v2.1` para aceptar `3124 mV` en `P8–P17` |

---

## 3. Notas Clave para Calibración Futura y Reporte ECOLORS
1. **Validación de la mejora `v2.0 → v2.1`:** `rev` (board con transistores quemados y continuidad `2 ↔ 20`) pasaba sin alerta roja en `v2.0`, pero en `v2.1` marcó **`P2I20 = 2630–2644 mV`** (vs `142 mV` en todos los sanos) y disparó **`PELIGRO`** al instante.
2. **Cabezal nuevo vs. usado funcional (`j`, `A` vs `js`):** Los nuevos (`j`, `A`) presentan `3124 mV` en `P8, P9, P10, P13, P15, P17`, mientras los funcionales usados (`js` y `#3`) caen a `~2196–2654 mV`. Ambos perfiles son válidos si `P19` (`~610–625 mV`), `P20` (`~688–695 mV`), `GND` y `P2` están bien.
3. **Siguiente mejora recomendada antes de cerrar calibración:** promediar `8–16` lecturas por pin en `medirMilliVolts()` para eliminar el parpadeo puntual `SANO ↔ RECUPERABLE` observado en `j` (`P19:595`) y `Marcado 8` (`P20:644`).
4. **Archivos de datos para seguir agregando mediciones:**
   - Serie `v2.1`: `mediciones_ecolors_v2_1.csv`
   - Serie `v2.0`: `mediciones_ecolors.csv`

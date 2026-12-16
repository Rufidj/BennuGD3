# gfx_glyph

## Funciones

### `int64_t bgc_gfx_font_glyph_get( int64_t fontid, int64_t c )`

> Cabecera: Copia el glifo `c` (en ISO 8859-1) en un grafico nuevo de la libreria 0; se anaden como puntos de control el desplazamiento y el avance del glifo. Devuelve su codigo, o 0.

<!-- contrato:Funciones:bgc_gfx_font_glyph_get -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_font_glyph_set( int64_t fontid, int64_t c, bgc_graph * map )`

> Cabecera: Sustituye el glifo `c` por una copia de `map`. Si `map` tiene al menos 3 puntos de control, el 1 es el desplazamiento y el 2 el avance; si no, se deducen del tamano. Devuelve 0 (como BGD2).

<!-- contrato:Funciones:bgc_gfx_font_glyph_set -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

/*
 *  Glifos de fuente como graficos (GLYPH_GET / GLYPH_SET de libmod_gfx/m_fnt.c).
 *  En fuentes creadas desde un unico grafico (atlas, font->fontmap) los glifos son recortes: glyph_get devuelve el recorte en un
 *  grafico nuevo; glyph_set convierte antes la fuente en glifos sueltos (cada letra un grafico) y sustituye la letra.
 */
#ifndef BGC_GFX_GLYPH_H
#define BGC_GFX_GLYPH_H

#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/gfx/bitmap.h>

BGC_BEGIN_DECLS

/* Copia el glifo `c` (en ISO 8859-1) en un grafico nuevo de la libreria 0; se anaden como puntos de control el desplazamiento
 * y el avance del glifo. Devuelve su codigo, o 0. */
BGC_API int64_t bgc_gfx_font_glyph_get( int64_t fontid, int64_t c );

/* Sustituye el glifo `c` por una copia de `map`. Si `map` tiene al menos 3 puntos de control, el 1 es el desplazamiento y
 * el 2 el avance; si no, se deducen del tamano. Devuelve 0 (como BGD2). */
BGC_API int64_t bgc_gfx_font_glyph_set( int64_t fontid, int64_t c, bgc_graph * map );

BGC_END_DECLS

#endif

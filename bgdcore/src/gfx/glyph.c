/*
 *  Glifos de fuente como graficos. Portado de libmod_gfx/m_fnt.c.
 *
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Licencia zlib, como el original.
 */
#include <bgdcore/bgdcore.h>
#include "gfx_priv.h"

/* NULL si la fuente no existe */
static bgc_font * glyph_font( int64_t fontid, int64_t c, unsigned char * code ) {
    bgc_font * font = bgc_gfx_font_get( fontid );
    unsigned char k = ( unsigned char ) c;
    if ( !font ) return NULL;
    if ( font->charset == BGC_CHARSET_CP850 ) k = bgc_iso8859_1_to_cp850[k];
    *code = k;
    return font;
}

int64_t bgc_gfx_font_glyph_get( int64_t fontid, int64_t c ) {
    unsigned char k;
    bgc_graph * map;
    bgc_font * font = glyph_font( fontid, c, &k );

    if ( !font ) return 0;

    if ( font->fontmap ) {
        /* fuente de atlas: no hay grafico por letra (glyph[] guarda su rectangulo), se recorta de la hoja */
        bgc_rect * r = &font->glyph[k].fontsource;
        if ( r->w <= 0 || r->h <= 0 ) return 0;
        if ( !( map = bgc_gfx_bitmap_new( 0, r->w, r->h, NULL ) ) ) return 0;
        bgc_gfx_clear( map );
        bgc_gfx_shader_deactivate();
        bgc_gfx_blit( map, NULL, 0, 0, BGC_B_NOCOLORKEY, 0, 100.0, 100.0, 0, 0, font->fontmap, r, 255, 255, 255, 255, BGC_BLEND_DISABLED, NULL );
    } else {
        if ( !font->glyph[k].glymap ) return 0;
        if ( !( map = bgc_gfx_bitmap_clone( font->glyph[k].glymap ) ) ) return 0;
    }
    map->code = bgc_gfx_bitmap_next_code();

    if ( !map->ncpoints ) bgc_gfx_bitmap_add_cpoint( map, map->width / 2, map->height / 2 );
    bgc_gfx_bitmap_add_cpoint( map, font->glyph[k].xoffset, font->glyph[k].yoffset );
    bgc_gfx_bitmap_add_cpoint( map, font->glyph[k].xadvance, font->glyph[k].yadvance );

    bgc_gfx_grlib_add_map( 0, map );
    return map->code;
}

/* Convierte una fuente de hoja (atlas) en una de glifos sueltos: cada letra pasa a ser un grafico propio recortado de la hoja,
 * con las mismas medidas, y la hoja se libera. Despues la fuente se comporta como cualquier .fnt (dibujo, medidas, GLYPH_GET).
 * Devuelve 1 si lo logra; 0 sin cambios si falta memoria. */
static int font_split_atlas( bgc_font * font ) {
    bgc_graph * maps[BGC_MAX_GLYPH];
    int k, j;

    for ( k = 0; k < BGC_MAX_GLYPH; k++ ) {
        bgc_rect * r = &font->glyph[k].fontsource;
        maps[k] = NULL;
        if ( r->w <= 0 || r->h <= 0 ) continue;

        maps[k] = bgc_gfx_bitmap_new( 0, r->w, r->h, NULL );
        if ( !maps[k] ) {
            for ( j = 0; j < k; j++ ) if ( maps[j] ) bgc_gfx_bitmap_destroy( maps[j] );
            return 0;
        }
        bgc_gfx_clear( maps[k] );
        bgc_gfx_shader_deactivate();
        bgc_gfx_blit( maps[k], NULL, 0, 0, BGC_B_NOCOLORKEY, 0, 100.0, 100.0, 0, 0, font->fontmap, r, 255, 255, 255, 255, BGC_BLEND_DISABLED, NULL );
        bgc_gfx_bitmap_add_cpoint( maps[k], 0, 0 );
    }

    /* glymap y fontsource comparten memoria (union): se escribe cuando ya no hace falta ningun recorte */
    for ( k = 0; k < BGC_MAX_GLYPH; k++ ) font->glyph[k].glymap = maps[k];
    bgc_gfx_bitmap_destroy( font->fontmap );
    font->fontmap = NULL;
    font->maxheight = 0;            /* se recalcula con los graficos */
    return 1;
}

int64_t bgc_gfx_font_glyph_set( int64_t fontid, int64_t c, bgc_graph * map ) {
    unsigned char k;
    bgc_font * font = glyph_font( fontid, c, &k );

    if ( !font || !map ) return 0;

    /* fuente de hoja: la primera vez que se cambia una letra se separan todas en graficos propios */
    if ( font->fontmap && !font_split_atlas( font ) ) return 0;

    if ( font->glyph[k].glymap ) {
        bgc_graph * old = font->glyph[k].glymap;
        /* from a file, it is not in library 0; set with GLYPH_SET, it is */
        if ( bgc_gfx_bitmap_get( 0, old->code ) == old ) bgc_gfx_grlib_unload_map( 0, old->code );
        else bgc_gfx_bitmap_destroy( old );
    }
    font->glyph[k].glymap = bgc_gfx_bitmap_clone( map );
    if ( !font->glyph[k].glymap ) return 0;

    font->glyph[k].glymap->code = bgc_gfx_bitmap_next_code();

    if ( map->ncpoints >= 3 && map->cpoints ) {
        font->glyph[k].xoffset = map->cpoints[1].x;
        font->glyph[k].yoffset = map->cpoints[1].y;
        font->glyph[k].xadvance = map->cpoints[2].x;
        font->glyph[k].yadvance = map->cpoints[2].y;
    } else {
        font->glyph[k].xoffset = 0;
        font->glyph[k].yoffset = 0;
        font->glyph[k].xadvance = map->width + map->width / 5;
        font->glyph[k].yadvance = map->height + map->height / 5;
        bgc_gfx_bitmap_add_cpoint( font->glyph[k].glymap, 0, 0 );
    }
    bgc_gfx_grlib_add_map( 0, font->glyph[k].glymap );
    return 0;
}

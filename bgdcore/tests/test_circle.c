/*
 * Circulos con SDL_Renderer (PS4, PS3): con transparencia cada punto se pinta una sola vez.
 * Antes el relleno unia todos los extremos de fila con una sola polilinea y las uniones cruzaban el circulo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bgdcore/bgdcore.h"

#define SIDE 230
#define C    115

static int fails = 0;

/* 128 = pintado una vez; a partir de 150 se ha pintado al menos dos veces */
static void check( bgc_graph * g, const char * what, int64_t r, int filled, int64_t * cache_size, void ** cache ) {
    bgc_gfx_clear_as( g, ( int ) BGC_BGDCOLOR( 0, 0, 0, 255 ) );
    if ( filled ) bgc_gfx_draw_circle_filled( g, NULL, C, C, r, cache_size, cache );
    else          bgc_gfx_draw_circle( g, NULL, C, C, r, cache_size, cache );

    int painted = 0, twice = 0, holes = 0;
    for ( int y = 0; y < SIDE; y++ ) {
        int first = -1, last = -1, row = 0;
        for ( int x = 0; x < SIDE; x++ ) {
            int v = ( int )( ( bgc_gfx_get_pixel( g, x, y ) >> 8 ) & 0xff );
            if ( v < 64 ) continue;
            if ( v > 150 ) twice++;
            if ( first < 0 ) first = x;
            last = x; row++; painted++;
        }
        if ( filled && row && row != last - first + 1 ) holes++;
    }

    int bad = twice || holes || ( r >= 0 && !painted ) || ( r < 0 && painted );
    if ( filled && r > 2 && ( painted < 3.0 * r * r || painted > 3.14159 * ( r + 1 ) * ( r + 1 ) ) ) bad = 1;
    if ( bad ) {
        if ( fails < 10 ) printf( "FAIL %s r=%d: pintados %d, repetidos %d, filas con huecos %d\n", what, ( int ) r, painted, twice, holes );
        fails++;
    }
}

int main( void ) {
    bgc_config cfg;
    memset( &cfg, 0, sizeof cfg );
    cfg.struct_size = sizeof cfg;
    cfg.flags = BGC_INIT_GFX;
    bgc_gfx_set_software( 1 );
    if ( bgc_init( &cfg ) != 0 ) { fprintf( stderr, "bgc_init: %s\n", bgc_last_error() ); return 2; }
    if ( bgc_gfx_set_mode( 320, 240, 0 ) < 0 ) { fprintf( stderr, "no hay video\n" ); return 2; }
    bgc_graph * g = bgc_gfx_bitmap_new_syslib( SIDE, SIDE );
    if ( !g ) { fprintf( stderr, "no hay grafico\n" ); return 2; }

    bgc_gfx_drawing_color_r = bgc_gfx_drawing_color_g = bgc_gfx_drawing_color_b = 255;
    bgc_gfx_drawing_color_a = 128;

    const int64_t radii[] = { -5, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 16, 21, 31, 32, 47, 64, 100, 110 };
    for ( int i = 0; i < ( int )( sizeof radii / sizeof *radii ); i++ ) {
        for ( int filled = 0; filled < 2; filled++ ) {
            const char * what = filled ? "relleno" : "contorno";
            int64_t size = 0; void * cache = NULL;
            check( g, what, radii[ i ], filled, NULL, NULL );           /* sin cache */
            check( g, what, radii[ i ], filled, &size, &cache );        /* crea la cache */
            if ( cache ) check( g, what, radii[ i ], filled, &size, &cache );  /* y la reutiliza */
            free( cache );
        }
    }

    bgc_gfx_grlib_unload_map( 0, g->code );
    bgc_shutdown();
    printf( fails ? "%d FALLOS\n" : "todo OK\n", fails );
    return fails != 0;
}

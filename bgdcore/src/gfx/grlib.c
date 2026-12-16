/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Copyright (C) 2002-2006 Fenix Team (Fenix)
 *  Copyright (C) 1999-2002 José Luis Cebrián Pagüe (Fenix)
 *
 *  This file is part of Bennu Game Development
 *
 *  This software is provided 'as-is', without any express or implied
 *  warranty. In no event will the authors be held liable for any damages
 *  arising from the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not
 *     claim that you wrote the original software. If you use this software
 *     in a product, an acknowledgment in the product documentation would be
 *     appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software.
 *
 *     3. This notice may not be removed or altered from any source
 *     distribution.
 *
 */

/* --------------------------------------------------------------------------- */

#include <bgdcore/gfx.h>
#include "gfx_priv.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>



/* --------------------------------------------------------------------------- */

bgc_grlib * bgc_gfx_syslib = 0;

static uint64_t * libs_bmp = NULL;
static int64_t libs_allocated = 0;
static int64_t libs_last = 0;
static bgc_grlib ** libs = NULL;

/* --------------------------------------------------------------------------- */

static bgc_grlib * grlib_create();

static bgc_graph * scrbitmap = NULL;

/* --------------------------------------------------------------------------- */

static void __grlib_destroy( bgc_grlib * lib ) {
    int i;

    for ( i = 0; i < lib->map_reserved; i++ ) bgc_gfx_bitmap_destroy( lib->maps[ i ] );

    free( lib->maps );
    free( lib );

}

/* --------------------------------------------------------------------------- */

int64_t bgc_gfx_grlib_newid() {
    int64_t n, nb, lim, ini;

    // Si tengo suficientes alocados, retorno el siguiente segun libs_last
    if ( libs_last < libs_allocated ) {
        if ( !BGC_bit_tst( libs_bmp, libs_last ) ) {
            BGC_bit_set( libs_bmp, libs_last );
            return libs_last++;
        }
    }

    // Ya no tengo mas espacio, entonces busco alguno libre entre ~+32 desde el ultimo fijo y ~-32 del ultimo asignado

    ini = ( libs_last < libs_allocated ) ? ( libs_last >> 6 ) : 0;
    lim = ( libs_allocated >> 6 );

    while ( 1 ) {
        for ( n = ini; n < lim ; n++ ) {
            if ( libs_bmp[n] != ( uint64_t ) 0xFFFFFFFFFFFFFFFF ) { // Aca hay 1 libre, busco cual es
                for ( nb = 0; nb < 64; nb++ ) {
                    if ( !BGC_bit_tst( libs_bmp + n, nb ) ) {
                        libs_last = ( n << 6 ) + nb;
                        BGC_bit_set( libs_bmp, libs_last );
                        return libs_last++;
                    }
                }
            }
        }
        if ( !ini ) break;
        lim = ini;
        ini = 0;
    }

    libs_last = libs_allocated;

    /* Increment space, no more slots availables
       256 new maps available for alloc */

    uint64_t * lb = ( uint64_t * ) realloc( libs_bmp, sizeof( uint64_t ) * ( ( libs_allocated + 256 ) >> 6 ) );
    if ( !lb ) return -1;

    libs_bmp = lb;

    bgc_grlib ** lbs = ( bgc_grlib ** ) realloc( libs, sizeof( bgc_grlib * ) * ( libs_allocated + 256 ) );
    if ( !lbs ) return -1;

    libs = lbs;

    libs_allocated += 256;

    memset( &libs_bmp[( libs_last >> 6 )], 0, sizeof( uint64_t ) * ( ( libs_allocated - libs_last ) >> 6 ) );
    memset( &libs[ libs_last ], 0, sizeof( bgc_grlib * ) * 256 );

    /* Devuelvo libs_last e incremento en 1, ya que ahora tengo BLOCK_INCR mas que antes */
    BGC_bit_set( libs_bmp, libs_last );

    return libs_last++;
}

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_grlib_new
 *
 *  Create a new library
 *
 *  PARAMS :
 *  None
 *
 *  RETURN VALUE :
 *      ID of the new library or -1 if error
 */

int64_t bgc_gfx_grlib_new() {
    bgc_grlib * lib = grlib_create();
    int64_t i;

    if ( !lib ) return -1;

    i = bgc_gfx_grlib_newid();
    if ( i == -1 ) {
        __grlib_destroy( lib );
        return -1;
    }

    libs[ i ] = lib;

    return ( i );
}

/* --------------------------------------------------------------------------- */
/* Static convenience function */

static bgc_grlib * grlib_create() {
    bgc_grlib * lib;

    lib = ( bgc_grlib * ) malloc( sizeof( bgc_grlib ) );
    if ( !lib ) return 0;

    lib->maps = ( bgc_graph ** ) calloc( 32, sizeof( bgc_graph * ) );
    if ( !lib->maps ) {
        free( lib );
        return 0;
    }

    lib->name[ 0 ] = 0;
    lib->map_reserved = 32;

    return lib;
}

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_grlib_get
 *
 *  Get a pointer to an library in memory given the internal ID
 *
 *  PARAMS :
 *  libid   Library code
 *
 *  RETURN VALUE :
 *      Pointer to the object required or NULL if it does not exist
 */

bgc_grlib * bgc_gfx_grlib_get( int64_t libid ) {
    if ( libid < 0 || libid >= libs_allocated ) return 0;
    return libs[ libid ];
}

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_grlib_destroy
 *
 *  Remove a library and all its maps from memory
 *
 *  PARAMS :
 *  libid   ID of the library
 *
 *  RETURN VALUE :
 *      0 if there wasn't a map with this code, 1 otherwise
 */

void bgc_gfx_grlib_destroy( int64_t libid ) {
    bgc_grlib * lib = bgc_gfx_grlib_get( libid );
    if ( !lib ) return;

    libs[ libid ] = 0;

    __grlib_destroy( lib );

    BGC_bit_clr( libs_bmp, libid );
}

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_grlib_unload_map
 *
 *  Remove a map from a library, if present
 *
 *  PARAMS :
 *  libid   ID of the library
 *  mapcode   ID of the map
 *
 *  RETURN VALUE :
 *      0 if there wasn't a map with this code, 1 otherwise
 */

int64_t bgc_gfx_grlib_unload_map( int64_t libid, int64_t mapcode ) {
    bgc_grlib * lib;

    if ( mapcode < 1 || mapcode > 999 ) lib = bgc_gfx_syslib;
    else                                lib = bgc_gfx_grlib_get( libid );

    if ( lib == NULL ) return 0;

    if ( lib->map_reserved <= mapcode ) return 0;
    if ( !lib->maps[ mapcode ] ) return 0;

    bgc_gfx_bitmap_destroy( lib->maps[ mapcode ] );
    lib->maps[ mapcode ] = 0;
    return 1;
}

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_grlib_add_map
 *
 *  Add a map to a graphic library. If any map with the same code
 *  is in the library, it will be unload first
 *
 *  PARAMS :
 *  lib    Pointer to the library
 *  map    Pointer to the graphic
 *         (fill map->code first!)
 *
 *  RETURN VALUE :
 *      -1 if error, a number >= 0 otherwise
 */

int64_t bgc_gfx_grlib_add_map( int64_t libid, bgc_graph * map ) {
    bgc_grlib * lib;

    if ( map->code < 1 || map->code > 999 ) lib = bgc_gfx_syslib;
    else                                    lib = bgc_gfx_grlib_get( libid );

    if ( !lib || map->code < 0 ) return -1;

    if ( map->code > 0 ) bgc_gfx_grlib_unload_map( libid, map->code );

    if ( lib->map_reserved <= map->code ) {
        bgc_graph ** lmaps;
        int new_reserved = ( map->code & ~0x003F ) + 64;

        lmaps = ( bgc_graph ** ) realloc( lib->maps, sizeof( bgc_graph* ) * new_reserved );
        if ( !lmaps ) return -1; // No memory
        lib->maps = lmaps;

        memset( lib->maps + lib->map_reserved, 0, ( new_reserved - lib->map_reserved ) * sizeof( bgc_graph * ) );
        lib->map_reserved = new_reserved;
    }

    lib->maps[ map->code ] = map;

    return map->code;
}

/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_bitmap_get
 *
 *  Get a bitmap using the DIV syntax (libcode, mapcode)
 *
 *  PARAMS :
 *      libid     Library code or 0 for system/global bitmap
 *      mapcode   Code of the bitmap
 *
 *  RETURN VALUE :
 *      Pointer to the graphic required or NULL if not found
 *
 */

bgc_graph * bgc_gfx_bitmap_get( int64_t libid, int64_t mapcode ) {
    bgc_grlib * lib = NULL;

    if ( !libid && !mapcode ) return NULL;

    if ( mapcode < 0 ) return NULL;

    /* Get the map from the system library
     * (the only one that can have more than 1000 maps)
     */
    if ( mapcode > 999 ) lib = bgc_gfx_syslib;

    if ( !lib ) lib = bgc_gfx_grlib_get( libid );

    /* Get the map from a library */

    if ( lib && lib->map_reserved > mapcode /*&& mapcode >= 0 */ ) return lib->maps[ mapcode ];

    return NULL;
}

/* --------------------------------------------------------------------------- */

bgc_graph * bgc_gfx_bitmap_new_syslib( int64_t w, int64_t h ) {
    bgc_graph * gr;

    gr = bgc_gfx_bitmap_new( 0, w, h, NULL );
    if ( !gr ) return NULL;

    gr->code = bgc_gfx_bitmap_next_code();
    if ( bgc_gfx_grlib_add_map( 0, gr ) == -1 ) {
        bgc_gfx_bitmap_destroy( gr );
        return NULL;
    }

    return gr;
}


/* --------------------------------------------------------------------------- */
/*
 *  FUNCTION : bgc_gfx_grlib_init
 *
 *  Create the system library. This should be called at program startup.
 *
 *  PARAMS :
 *  None
 *
 *  RETURN VALUE :
 *      None
 *
 */

void bgc_gfx_grlib_init() {
    if ( !bgc_gfx_syslib ) bgc_gfx_syslib = grlib_create();
}

/* --------------------------------------------------------------------------- */

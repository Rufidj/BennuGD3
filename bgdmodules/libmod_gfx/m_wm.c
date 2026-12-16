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



#include <stdlib.h>

#include "bgdrtm.h"
#include "bgddl.h"

#include "xstrings.h"

#include "bgd_gfx_link.h"
#include "libmod_gfx.h"

#include "dlvaracc.h"

/* --------------------------------------------------------------------------- */
/* Window Manager                                                              */
/* --------------------------------------------------------------------------- */

int64_t libmod_gfx_set_title( INSTANCE * my, int64_t * params ) {
    bgc_gfx_set_caption( ( char * )string_get( params[0] ) ) ;
    string_discard( params[0] );
    return 1 ;
}

/* --------------------------------------------------------------------------- */

int64_t libmod_gfx_set_icon( INSTANCE * my, int64_t * params ) {
    bgc_gfx_set_icon( bgc_gfx_bitmap_get( params[0], params[1] ) );
    return 1 ;
}

/* --------------------------------------------------------------------------- */
/* Ventana: libbgdcore (gfx/window.h) */

#define PI64( n )   ( ( int64_t * ) ( intptr_t ) params[ n ] )

int64_t libmod_gfx_hide_window( INSTANCE * my, int64_t * params )    { bgc_gfx_window_hide();     return 1; }
int64_t libmod_gfx_show_window( INSTANCE * my, int64_t * params )    { bgc_gfx_window_show();     return 1; }
int64_t libmod_gfx_minimize( INSTANCE * my, int64_t * params )       { bgc_gfx_window_minimize(); return 1; }
int64_t libmod_gfx_maximize( INSTANCE * my, int64_t * params )       { bgc_gfx_window_maximize(); return 1; }
int64_t libmod_gfx_raise_window( INSTANCE * my, int64_t * params )   { bgc_gfx_window_raise();    return 1; }
int64_t libmod_gfx_restore_window( INSTANCE * my, int64_t * params ) { bgc_gfx_window_restore();  return 1; }

int64_t libmod_gfx_move_window( INSTANCE * my, int64_t * params ) {
    return bgc_gfx_window_move( params[0], params[1] );
}

int64_t libmod_gfx_get_window_pos( INSTANCE * my, int64_t * params ) {
    return bgc_gfx_window_get_pos( PI64( 0 ), PI64( 1 ) );
}

int64_t libmod_gfx_get_window_size( INSTANCE * my, int64_t * params ) {
    bgc_gfx_window_get_size( PI64( 0 ), PI64( 1 ), PI64( 2 ), PI64( 3 ), PI64( 4 ), PI64( 5 ) );
    return 1;
}

int64_t libmod_gfx_get_desktop_size( INSTANCE * my, int64_t * params ) {
    return bgc_gfx_desktop_get_size( PI64( 0 ), PI64( 1 ) );
}

int64_t libmod_gfx_get_display_orientation( INSTANCE * my, int64_t * params ) {
    return bgc_gfx_display_get_orientation();
}

int64_t libmod_gfx_set_dpi_aware( INSTANCE * my, int64_t * params ) {
    bgc_gfx_window_set_dpi_aware();
    return 1;
}

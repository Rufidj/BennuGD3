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
/*
 *  Matematica de objetos (ADVANCE, GET_ANGLE, GET_DIST, GET_REAL_POINT, GET_REAL_BOX_VERTEX...): enlace con el interprete.
 *  Los calculos estan en libbgdcore (gfx/mathobj.h).
 */
/* --------------------------------------------------------------------------- */

#include <stdlib.h>

#include "bgdrtm.h"
#include "bgddl.h"
#include "bgd_dispatch.h"

#include "bgd_gfx_link.h"
#include "libmod_gfx.h"

#include "dlvaracc.h"

/* --------------------------------------------------------------------------- */

#define PDOUBLE( n )    ( *( double * ) &params[ n ] )

static inline int64_t __get_angle( INSTANCE * a, INSTANCE * b ) {
    if ( !a || !b ) return -1;
    return bgc_gfx_get_angle( BGD_INSTANCE( a ), BGD_INSTANCE( b ) );
}

static inline int64_t __get_distance( INSTANCE * a, INSTANCE * b ) {
    double d = ( !a || !b ) ? -1.0 : bgc_gfx_get_distance( BGD_INSTANCE( a ), BGD_INSTANCE( b ) );    /* la funcion devuelve un double */
    return *( int64_t * ) &d;
}

/* --------------------------------------------------------------------------- */

int64_t libmod_gfx_advance( INSTANCE * my, int64_t * params ) {
    bgc_gfx_advance( BGD_INSTANCE( my ), PDOUBLE( 0 ) );
    return 1 ;
}

int64_t libmod_gfx_xadvance( INSTANCE * my, int64_t * params ) {
    bgc_gfx_xadvance( BGD_INSTANCE( my ), params[ 0 ], PDOUBLE( 1 ) );
    return 1 ;
}

int64_t libmod_gfx_get_angle( INSTANCE * my, int64_t * params ) {
    return __get_angle( my, instance_get( params[ 0 ] ) );
}

int64_t libmod_gfx_get_angle2( INSTANCE * my, int64_t * params ) {
    return __get_angle( instance_get( params[ 0 ] ), instance_get( params[ 1 ] ) );
}

int64_t libmod_gfx_get_dist( INSTANCE * my, int64_t * params ) {
    return __get_distance( my, instance_get( params[ 0 ] ) );
}

int64_t libmod_gfx_get_dist2( INSTANCE * my, int64_t * params ) {
    return __get_distance( instance_get( params[ 0 ] ), instance_get( params[ 1 ] ) );
}

/* --------------------------------------------------------------------------- */

int64_t libmod_gfx_get_real_point( INSTANCE * my, int64_t * params ) {
    return bgc_gfx_get_real_cpoint( BGD_INSTANCE( my ), params[ 0 ], ( double * ) ( intptr_t ) params[ 1 ], ( double * ) ( intptr_t ) params[ 2 ] );
}

int64_t libmod_gfx_get_real_point2( INSTANCE * my, int64_t * params ) {
    my = instance_get( params[ 0 ] );
    if ( !my ) return 0;
    return libmod_gfx_get_real_point( my, &params[ 1 ] );
}

int64_t libmod_gfx_get_real_point3( INSTANCE * my, int64_t * params ) {
    my = instance_get( params[ 0 ] );
    if ( !my ) return 0;
    return bgc_gfx_get_real_point( BGD_INSTANCE( my ), PDOUBLE( 1 ), PDOUBLE( 2 ), ( double * ) ( intptr_t ) params[ 3 ], ( double * ) ( intptr_t ) params[ 4 ] );
}

/* --------------------------------------------------------------------------- */

static inline int64_t __get_real_box_vertex( bgc_graph * graph, INSTANCE * my, int64_t * params ) {
    return bgc_gfx_get_real_box_vertex( BGD_INSTANCE( my ), graph, params[ 0 ], ( double * ) ( intptr_t ) params[ 1 ], ( int64_t * ) ( intptr_t ) params[ 2 ] );
}

int64_t libmod_gfx_get_real_box_vertex( INSTANCE * my, int64_t * params ) {
    bgc_graph * graph = bgc_gfx_bitmap_get( params[ 0 ], params[ 1 ] );
    if ( !graph ) return 0;
    return __get_real_box_vertex( graph, my, &params[ 2 ] );
}

int64_t libmod_gfx_get_real_box_vertex2( INSTANCE * my, int64_t * params ) {
    my = instance_get( params[ 0 ] );
    if ( !my ) return 0;
    return libmod_gfx_get_real_box_vertex( my, &params[ 1 ] );
}

int64_t libmod_gfx_get_real_box_vertex3( INSTANCE * my, int64_t * params ) {
    bgc_graph * graph = instance_graph( my );
    if ( !graph ) return 0;
    return __get_real_box_vertex( graph, my, params );
}

/* --------------------------------------------------------------------------- */

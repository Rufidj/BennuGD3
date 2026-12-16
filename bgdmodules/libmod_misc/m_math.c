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

#define _GNU_SOURCE
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <bgdcore/fmath.h>
#include <bgdcore/math.h>
#include <bgdcore/geometry.h>

#include "bgddl.h"
#include "libmod_misc.h"

/* BGD3: las funciones matematicas estan en libbgdcore (bgdcore/math.h, fmath.h y geometry.h). Aqui solo se leen los
   parametros del interprete (los double viajan como los bits de un int64) y se devuelve el resultado. */

#define D( i )      ( *( double * ) &params[i] )
#define RET_D( v )  do { double _r = ( v ); return *( int64_t * ) &_r; } while ( 0 )
#define PTR( i )    ( *( int64_t * )( intptr_t ) params[i] )
#define STORE_D( i, v )  do { double _v = ( v ); PTR( i ) = *( int64_t * ) &_v; } while ( 0 )

/* --------------------------------------------------------------------------- */
/* libm directo */

int64_t libmod_misc_math_abs  ( INSTANCE * my, int64_t * params ) { RET_D( D( 0 ) < 0 ? -D( 0 ) : D( 0 ) ); }   /* no fabs(): -0.0 se queda como estaba */
int64_t libmod_misc_math_exp  ( INSTANCE * my, int64_t * params ) { RET_D( exp( D( 0 ) ) ); }
int64_t libmod_misc_math_log  ( INSTANCE * my, int64_t * params ) { RET_D( log( D( 0 ) ) ); }
int64_t libmod_misc_math_log10( INSTANCE * my, int64_t * params ) { RET_D( log10( D( 0 ) ) ); }
int64_t libmod_misc_math_pow  ( INSTANCE * my, int64_t * params ) { RET_D( pow( D( 0 ), D( 1 ) ) ); }
int64_t libmod_misc_math_sqrt ( INSTANCE * my, int64_t * params ) { RET_D( sqrt( D( 0 ) ) ); }
int64_t libmod_misc_math_fmod ( INSTANCE * my, int64_t * params ) { RET_D( fmod( D( 0 ), D( 1 ) ) ); }
int64_t libmod_misc_math_round( INSTANCE * my, int64_t * params ) { RET_D( round( D( 0 ) ) ); }
int64_t libmod_misc_math_floor( INSTANCE * my, int64_t * params ) { RET_D( floor( D( 0 ) ) ); }
int64_t libmod_misc_math_ceil ( INSTANCE * my, int64_t * params ) { RET_D( ceil( D( 0 ) ) ); }
int64_t libmod_misc_math_trunc( INSTANCE * my, int64_t * params ) { RET_D( trunc( D( 0 ) ) ); }
int64_t libmod_misc_math_isinf  ( INSTANCE * my, int64_t * params ) { double v = D( 0 ); return isinf( v ) ? ( v < 0 ? -1 : 1 ) : 0; }   /* como glibc: +-1 segun el signo (otras libm devuelven cualquier valor distinto de 0) */
int64_t libmod_misc_math_isnan  ( INSTANCE * my, int64_t * params ) { return isnan( D( 0 ) ) ? 1 : 0; }
int64_t libmod_misc_math_finite ( INSTANCE * my, int64_t * params ) { return isfinite( D( 0 ) ) ? 1 : 0; }

int64_t libmod_misc_math_min( INSTANCE * my, int64_t * params ) { RET_D( D( 0 ) < D( 1 ) ? D( 0 ) : D( 1 ) ); }
int64_t libmod_misc_math_max( INSTANCE * my, int64_t * params ) { RET_D( D( 0 ) > D( 1 ) ? D( 0 ) : D( 1 ) ); }

/* --------------------------------------------------------------------------- */
/* angulos (milesimas de grado) */

int64_t libmod_misc_math_cos  ( INSTANCE * my, int64_t * params ) { RET_D( bgc_cos_deg( params[0] ) ); }
int64_t libmod_misc_math_sin  ( INSTANCE * my, int64_t * params ) { RET_D( bgc_sin_deg( params[0] ) ); }
int64_t libmod_misc_math_tan  ( INSTANCE * my, int64_t * params ) { RET_D( bgc_tan_deg( params[0] ) ); }
int64_t libmod_misc_math_acos ( INSTANCE * my, int64_t * params ) { RET_D( bgc_acos_deg( D( 0 ) ) ); }
int64_t libmod_misc_math_asin ( INSTANCE * my, int64_t * params ) { RET_D( bgc_asin_deg( D( 0 ) ) ); }
int64_t libmod_misc_math_atan ( INSTANCE * my, int64_t * params ) { RET_D( bgc_atan_deg( D( 0 ) ) ); }
int64_t libmod_misc_math_atan2( INSTANCE * my, int64_t * params ) { RET_D( bgc_atan2_deg( D( 0 ), D( 1 ) ) ); }
int64_t libmod_misc_math_rad  ( INSTANCE * my, int64_t * params ) { RET_D( bgc_rad_from_deg( params[0] ) ); }
int64_t libmod_misc_math_deg  ( INSTANCE * my, int64_t * params ) { return bgc_deg_from_rad( D( 0 ) ); }

int64_t libmod_misc_math_near_angle( INSTANCE * my, int64_t * params ) { return bgc_near_angle( params[0], params[1], params[2] ); }
int64_t libmod_misc_math_fget_angle( INSTANCE * my, int64_t * params ) { return bgc_point_angle( D( 0 ), D( 1 ), D( 2 ), D( 3 ) ); }
int64_t libmod_misc_math_fget_dist ( INSTANCE * my, int64_t * params ) { RET_D( bgc_point_distance( D( 0 ), D( 1 ), D( 2 ), D( 3 ) ) ); }
int64_t libmod_misc_math_mag       ( INSTANCE * my, int64_t * params ) { RET_D( bgc_magnitude( D( 0 ), D( 1 ) ) ); }
int64_t libmod_misc_math_get_distx ( INSTANCE * my, int64_t * params ) { RET_D( bgc_distx( params[0], D( 1 ) ) ); }
int64_t libmod_misc_math_get_disty ( INSTANCE * my, int64_t * params ) { RET_D( bgc_disty( params[0], D( 1 ) ) ); }

/* --------------------------------------------------------------------------- */
/* rangos, interpolacion y signos */

int64_t libmod_misc_math_modulus( INSTANCE * my, int64_t * params ) { RET_D( bgc_modulus( D( 0 ), D( 1 ) ) ); }

int64_t libmod_misc_math_clamp_double  ( INSTANCE * my, int64_t * params ) { RET_D( bgc_clamp( D( 0 ), D( 1 ), D( 2 ) ) ); }
int64_t libmod_misc_math_clamp         ( INSTANCE * my, int64_t * params ) { return bgc_clamp_int( params[0], params[1], params[2] ); }
int64_t libmod_misc_math_between_double( INSTANCE * my, int64_t * params ) { return bgc_between( D( 0 ), D( 1 ), D( 2 ) ); }
int64_t libmod_misc_math_between       ( INSTANCE * my, int64_t * params ) { return bgc_between_int( params[0], params[1], params[2] ); }
int64_t libmod_misc_math_towards_double( INSTANCE * my, int64_t * params ) { RET_D( bgc_towards( D( 0 ), D( 1 ), D( 2 ) ) ); }
int64_t libmod_misc_math_towards       ( INSTANCE * my, int64_t * params ) { return bgc_towards_int( params[0], params[1], params[2] ); }
int64_t libmod_misc_math_wrap          ( INSTANCE * my, int64_t * params ) { return bgc_wrap_int( params[0], params[1], params[2] ); }
int64_t libmod_misc_math_lerp          ( INSTANCE * my, int64_t * params ) { RET_D( bgc_lerp( D( 0 ), D( 1 ), D( 2 ) ) ); }
int64_t libmod_misc_math_invert_lerp   ( INSTANCE * my, int64_t * params ) { RET_D( bgc_inverse_lerp( D( 0 ), D( 1 ), D( 2 ) ) ); }
int64_t libmod_misc_math_check_range_double( INSTANCE * my, int64_t * params ) { return bgc_range_check( D( 0 ), D( 1 ), D( 2 ) ); }
int64_t libmod_misc_math_check_range   ( INSTANCE * my, int64_t * params ) { return bgc_range_check_int( params[0], params[1], params[2] ); }
int64_t libmod_misc_math_remap_double  ( INSTANCE * my, int64_t * params ) { RET_D( bgc_remap( D( 0 ), D( 1 ), D( 2 ), D( 3 ), D( 4 ) ) ); }
int64_t libmod_misc_math_remap         ( INSTANCE * my, int64_t * params ) { return bgc_remap_int( params[0], params[1], params[2], params[3], params[4] ); }
int64_t libmod_misc_math_normalize_double( INSTANCE * my, int64_t * params ) { RET_D( bgc_normalize( D( 0 ), D( 1 ), D( 2 ) ) ); }
int64_t libmod_misc_math_normalize     ( INSTANCE * my, int64_t * params ) { RET_D( bgc_normalize( ( double ) params[0], ( double ) params[1], ( double ) params[2] ) ); }
int64_t libmod_misc_math_sgn           ( INSTANCE * my, int64_t * params ) { RET_D( bgc_sign( D( 0 ) ) ); }
int64_t libmod_misc_math_sgn2          ( INSTANCE * my, int64_t * params ) { return bgc_sign_int( params[0] ); }
int64_t libmod_misc_math_frac          ( INSTANCE * my, int64_t * params ) { RET_D( bgc_frac( D( 0 ) ) ); }
int64_t libmod_misc_math_decimal       ( INSTANCE * my, int64_t * params ) { RET_D( bgc_decimal( D( 0 ) ) ); }

/* --------------------------------------------------------------------------- */
/* geometria: las funciones de C devuelven los puntos por punteros a double; BGD los quiere como bits de int64 */

int64_t libmod_misc_math_intersect_circle( INSTANCE * my, int64_t * params ) {
    double x1, y1, x2, y2;
    int n = bgc_intersect_circle_circle( D( 0 ), D( 1 ), D( 4 ), D( 2 ), D( 3 ), D( 5 ), &x1, &y1, &x2, &y2 );

    if ( n >= 1 ) { STORE_D( 6, x1 ); STORE_D( 7, y1 ); }
    if ( n >= 2 ) { STORE_D( 8, x2 ); STORE_D( 9, y2 ); }
    return n;
}

int64_t libmod_misc_math_intersect( INSTANCE * my, int64_t * params ) {
    double x, y;

    if ( !bgc_intersect_segment_segment( D( 0 ), D( 1 ), D( 2 ), D( 3 ), D( 4 ), D( 5 ), D( 6 ), D( 7 ), &x, &y ) ) return 0;
    STORE_D( 8, x );
    STORE_D( 9, y );
    return 1;
}

int64_t libmod_misc_math_intersect_line_circle( INSTANCE * my, int64_t * params ) {
    double x1, y1, x2, y2;
    int n = bgc_intersect_segment_circle( D( 0 ), D( 1 ), D( 2 ), D( 3 ), D( 4 ), D( 5 ), D( 6 ), &x1, &y1, &x2, &y2 );

    if ( n >= 1 ) { STORE_D( 7, x1 ); STORE_D( 8, y1 ); }
    if ( n >= 2 ) { STORE_D( 9, x2 ); STORE_D( 10, y2 ); }
    return n;
}

int64_t libmod_misc_math_parallel_through_point( INSTANCE * my, int64_t * params ) {
    double x4, y4, x5, y5;
    double dist = bgc_parallel_through_point( D( 0 ), D( 1 ), D( 2 ), D( 3 ), D( 4 ), D( 5 ), &x4, &y4, &x5, &y5 );

    STORE_D( 6, x4 ); STORE_D( 7, y4 ); STORE_D( 8, x5 ); STORE_D( 9, y5 );
    RET_D( dist );
}

int64_t libmod_misc_math_orthogonal_projection( INSTANCE * my, int64_t * params ) {
    double x0, y0;
    double dist = bgc_orthogonal_projection( D( 0 ), D( 1 ), D( 2 ), D( 3 ), D( 4 ), D( 5 ), &x0, &y0 );

    STORE_D( 6, x0 ); STORE_D( 7, y0 );
    RET_D( dist );
}

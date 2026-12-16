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

/* Funciones extraidas tal cual de bgdmodules/libmod_misc/m_math.c (BGD2); solo cambian nombre y linkage. */
#include <math.h>
#include <float.h>
#include <bgdcore/geometry.h>

/* --------------------------------------------------------------------------- */

int bgc_intersect_circle_circle(
    double cx1,
    double cy1,
    double r1,
    double cx2,
    double cy2,
    double r2,
    double *ix1,
    double *iy1,
    double *ix2,
    double *iy2
) {
    const double dx = cx2 - cx1;
    const double dy = cy2 - cy1;

    const double d2 = dx * dx + dy * dy;

    if ( d2 <= DBL_EPSILON ) return 0;

    const double d = sqrt( d2 );

    if ( d > r1 + r2 ) return 0;

    if ( d < fabs( r1 - r2 ) ) return 0;

    const double a = ( r1 * r1 - r2 * r2 + d2 ) / ( 2.0 * d );

    const double h2 = r1 * r1 - a * a;

    if ( h2 < 0.0 ) return 0;

    const double h = sqrt( h2 );

    const double invd = 1.0 / d;

    const double xm = cx1 + a * dx * invd;

    const double ym = cy1 + a * dy * invd;

    const double rx = -dy * h * invd;

    const double ry = dx * h * invd;

    *ix1 = xm + rx;
    *iy1 = ym + ry;

    if ( h <= DBL_EPSILON ) return 1;

    *ix2 = xm - rx;
    *iy2 = ym - ry;

    return 2;
}

/* --------------------------------------------------------------------------- */

int bgc_intersect_segment_segment(
    double x1,
    double y1,
    double x2,
    double y2,
    double x3,
    double y3,
    double x4,
    double y4,
    double *ix,
    double *iy
) {
    const double dx1 = x2 - x1;
    const double dy1 = y2 - y1;

    const double dx2 = x4 - x3;
    const double dy2 = y4 - y3;

    const double den = dx1 * dy2 - dy1 * dx2;

    if ( fabs( den ) <= DBL_EPSILON ) return 0;

    const double rx = x3 - x1;
    const double ry = y3 - y1;

    const double invden = 1.0 / den;

    const double t = ( rx * dy2 - ry * dx2 ) * invden;

    if ( t < 0.0 || t > 1.0 ) return 0;

    const double u = ( rx * dy1 - ry * dx1 ) * invden;

    if ( u < 0.0 || u > 1.0 ) return 0;

    *ix = x1 + t * dx1;
    *iy = y1 + t * dy1;

    return 1;
}

/* --------------------------------------------------------------------------- */

int bgc_intersect_segment_circle(
    double x1,
    double y1,
    double x2,
    double y2,
    double cx,
    double cy,
    double r,
    double *xa,
    double *ya,
    double *xb,
    double *yb
) {
    const double dx = x2 - x1;
    const double dy = y2 - y1;

    const double fx = x1 - cx;
    const double fy = y1 - cy;

    const double a = dx * dx + dy * dy;

    if ( a <= DBL_EPSILON ) return 0;

    const double b = 2.0 * ( fx * dx + fy * dy );
    const double c = fx * fx + fy * fy - r * r;

    const double disc = b * b - 4.0 * a * c;

    if ( disc < 0.0 ) return 0;

    const double root = sqrt( disc );

    const double inv2a = 0.5 / a;

    int n = 0;

    double t = ( -b - root ) * inv2a;

    if ( t >= 0.0 && t <= 1.0 ) {
        *xa = x1 + t * dx;
        *ya = y1 + t * dy;
        n++;
    }

    if ( disc > DBL_EPSILON ) {

        t = ( -b + root ) * inv2a;

        if ( t >= 0.0 && t <= 1.0 ) {

            if ( n ) {
                *xb = x1 + t * dx;
                *yb = y1 + t * dy;
            } else {
                *xa = x1 + t * dx;
                *ya = y1 + t * dy;
            }

            n++;
        }
    }

    return n;
}

/* --------------------------------------------------------------------------- */

double bgc_parallel_through_point(
    double x1,
    double y1,
    double x2,
    double y2,
    double px,
    double py,
    double *x4,
    double *y4,
    double *x5,
    double *y5
) {
    const double dx = x2 - x1;
    const double dy = y2 - y1;

    const double len2 = dx * dx + dy * dy;

    if ( len2 <= DBL_EPSILON ) {
        *x4 = x1;
        *y4 = y1;
        *x5 = x2;
        *y5 = y2;
        return 0.0;
    }

    const double invlen = 1.0 / sqrt( len2 );

    const double nx = -dy * invlen;
    const double ny =  dx * invlen;

    const double off = ( px - x1 ) * nx + ( py - y1 ) * ny;

    const double ox = nx * off;
    const double oy = ny * off;

    *x4 = x1 + ox;
    *y4 = y1 + oy;

    *x5 = x2 + ox;
    *y5 = y2 + oy;

    return fabs( off );
}

/* --------------------------------------------------------------------------- */

double bgc_orthogonal_projection(
    double x1,
    double y1,
    double x2,
    double y2,
    double px,
    double py,
    double *projx,
    double *projy
) {
    const double dx = x2 - x1;
    const double dy = y2 - y1;

    const double len2 = dx * dx + dy * dy;

    double x0;
    double y0;

    if ( len2 <= DBL_EPSILON ) {

        x0 = x1;
        y0 = y1;

    } else {

        const double t = ( ( px - x1 ) * dx + ( py - y1 ) * dy ) / len2;

        x0 = x1 + t * dx;
        y0 = y1 + t * dy;
    }

    *projx = x0;
    *projy = y0;

    const double ddx = px - x0;
    const double ddy = py - y0;

    return sqrt( ddx * ddx + ddy * ddy );
}

/* --------------------------------------------------------------------------- */


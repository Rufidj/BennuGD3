/*
 *  Geometria de objetos en pantalla. Portado de libmod_gfx/m_mathgfx.c.
 *
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Licencia zlib, como el original.
 */
#include <bgdcore/bgdcore.h>
#include <bgdcore/unaligned.h>
#include "gfx_priv.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define R(o) ( ( bgc_render * ) ( o )->render )

static void scale_resolution( double * v, int n, int64_t resolution ) {
    int i;
    if ( resolution > 0 ) for ( i = 0; i < n; i++ ) v[i] *= resolution;
    else if ( resolution < 0 ) for ( i = 0; i < n; i++ ) v[i] /= -resolution;
}

void bgc_gfx_xadvance( bgc_instance * o, int64_t angle, double distance ) {
    if ( !o || !o->render ) return;
    R( o )->x += bgc_cos_deg( angle ) * distance;
    R( o )->y -= bgc_sin_deg( angle ) * distance;
}

void bgc_gfx_advance( bgc_instance * o, double distance ) {
    if ( !o || !o->render ) return;
    bgc_gfx_xadvance( o, R( o )->angle, distance );
}

int64_t bgc_gfx_get_angle( const bgc_instance * a, const bgc_instance * b ) {
    double dx, dy, angle;
    if ( !a || !b || !a->render || !b->render ) return -1;

    dx = R( b )->x - R( a )->x;
    dy = R( b )->y - R( a )->y;

    angle = atan2( -dy, dx ) * ( 180000.0 / M_PI );
    if ( angle < 0.0 ) angle += 360000.0;

    return ( int64_t ) angle;
}

double bgc_gfx_get_distance( bgc_instance * a, bgc_instance * b ) {
    int64_t res;
    double x1, y1, x2, y2, dx, dy, ret;

    if ( !a || !b || !a->render || !b->render ) return -1.0;

    x1 = R( a )->x; y1 = R( a )->y;
    x2 = R( b )->x; y2 = R( b )->y;
    res = R( a )->resolution;

    BGC_RESOLXY( a, x1, y1 );
    BGC_RESOLXY( b, x2, y2 );

    dx = ( x2 - x1 );
    dy = ( y2 - y1 );
    ret = sqrt( dx * dx + dy * dy );

    if ( res > 0 ) ret *= res;
    else if ( res < 0 ) ret /= -res;

    return ret;
}

static void graph_center( bgc_instance * o, bgc_graph * g, double * cx, double * cy ) {
    *cx = R( o )->center.x;
    *cy = R( o )->center.y;
    if ( *cx == BGC_POINT_UNDEFINED || *cy == BGC_POINT_UNDEFINED ) {
        if ( g->ncpoints && g->cpoints[0].x != BGC_CPOINT_UNDEFINED ) {
            *cx = g->cpoints[0].x;
            *cy = g->cpoints[0].y;
        } else {
            *cx = g->width / 2.0;
            *cy = g->height / 2.0;
        }
    }
}

static void real_point( bgc_instance * o, bgc_graph * g, double px, double py, double * x, double * y ) {
    int64_t sx = 1, sy = -1, angle = 0, flags;
    double ox, oy, centerx, centery, dx, dy, size_x, size_y, c, s, out[2];

    ox = R( o )->x;
    oy = R( o )->y;
    BGC_RESOLXY( o, ox, oy );

    graph_center( o, g, &centerx, &centery );

    if ( !R( o )->xgraph ) angle = R( o )->angle;
    flags = R( o )->flags;
    if ( flags & BGC_B_HMIRROR ) sx = -1;
    if ( flags & BGC_B_VMIRROR ) sy = 1;

    size_x = R( o )->size_x;
    size_y = R( o )->size_y;
    if ( size_x == 100.0 && size_y == 100.0 ) size_x = size_y = R( o )->size;

    dx = ( px - centerx ) * size_x;
    dy = ( py - centery ) * size_y;

    c = bgc_cos_deg( angle );
    s = bgc_sin_deg( angle );

    out[0] = ox + ( dx * c + dy * s ) * sx / 100.0;
    out[1] = oy + ( dx * s - dy * c ) * sy / 100.0;
    scale_resolution( out, 2, R( o )->resolution );

    bgc_st_double( x, out[0] );
    bgc_st_double( y, out[1] );
}

int bgc_gfx_get_real_point( bgc_instance * o, double px, double py, double * x, double * y ) {
    bgc_graph * g;
    if ( !o || !o->render || !x || !y ) return 0;
    if ( !( g = bgc_gfx_instance_graph( o ) ) ) return 0;
    real_point( o, g, px, py, x, y );
    return 1;
}

int bgc_gfx_get_real_cpoint( bgc_instance * o, int64_t index, double * x, double * y ) {
    bgc_graph * g;
    if ( !o || !o->render || !x || !y ) return 0;
    if ( !( g = bgc_gfx_instance_graph( o ) ) ) return 0;
    if ( !( index >= 0 && index < ( int64_t ) g->ncpoints ) ) return 0;

    if ( g->cpoints[index].x == BGC_CPOINT_UNDEFINED || g->cpoints[index].y == BGC_CPOINT_UNDEFINED ) {
        bgc_st_double( x, R( o )->x );
        bgc_st_double( y, R( o )->y );
        return 1;
    }

    real_point( o, g, ( double ) g->cpoints[index].x, ( double ) g->cpoints[index].y, x, y );
    return 1;
}

int bgc_gfx_get_real_box_vertex( bgc_instance * o, bgc_graph * graph, int64_t code, double * vertices, int64_t * radius ) {
    int64_t width = 0, height = 0;
    double x = 0.0, y = 0.0, center_x, center_y, scale_x, scale_y, x0, y0, sx, sy, c, s;
    double lef_x, top_y, rig_x, bot_y, delta_x, delta_y, out[8];
    int i;
    bgc_cbox vcbox = { 0 };
    bgc_cbox * cbox = &vcbox;
    bgc_render * r;

    if ( !o || !o->render || !vertices ) return 0;
    if ( !graph && !( graph = bgc_gfx_instance_graph( o ) ) ) return 0;
    r = R( o );

    if ( code == -1 ) {
        cbox->code   = -1;
        const bgc_collider * k = ( const bgc_collider * ) o->collider;
        cbox->shape  = k ? k->shape : 0;
        cbox->x      = k ? k->cbox_x : BGC_POINT_UNDEFINED;
        cbox->y      = k ? k->cbox_y : BGC_POINT_UNDEFINED;
        cbox->width  = k ? k->cbox_width : 0;
        cbox->height = k ? k->cbox_height : 0;
    } else if ( !( cbox = bgc_gfx_bitmap_get_cbox( graph, code ) ) ) {
        return 0;
    }

    scale_x = r->size_x / 100.0;
    scale_y = r->size_y / 100.0;
    if ( scale_x == 1.0 && scale_y == 1.0 ) scale_x = scale_y = r->size / 100.0;
    if ( scale_x < 0.0 ) scale_x = 0.0;
    if ( scale_y < 0.0 ) scale_y = 0.0;

    graph_center( o, graph, &center_x, &center_y );

    switch ( cbox->shape ) {
        case BGC_BITMAP_CB_SHAPE_BOX:
        default:
            x = cbox->x == BGC_POINT_UNDEFINED ? 0 : cbox->x;
            y = cbox->y == BGC_POINT_UNDEFINED ? 0 : cbox->y;
            width = ( cbox->width < 1 ) ? ( int64_t ) graph->width : cbox->width;
            height = ( cbox->height < 1 ) ? ( int64_t ) graph->height : cbox->height;
            break;

        case BGC_BITMAP_CB_SHAPE_CIRCLE:
            x = cbox->x == BGC_POINT_UNDEFINED ? center_x : cbox->x;
            y = cbox->y == BGC_POINT_UNDEFINED ? center_y : cbox->y;
            width = cbox->width;                                   /* el ancho es el radio */
            if ( cbox->width < 1 ) {
                switch ( cbox->width ) {
                    case BGC_BITMAP_CB_CIRCLE_GRAPH_SIZE:
                    case BGC_BITMAP_CB_CIRCLE_GRAPH_AVERAGE_SIZE:
                    default:                                  width = 0.5 + ( graph->width + graph->height ) / 4.0; break;
                    case BGC_BITMAP_CB_CIRCLE_GRAPH_WIDTH:    width = 0.5 + graph->width / 2.0; break;
                    case BGC_BITMAP_CB_CIRCLE_GRAPH_HEIGHT:   width = 0.5 + graph->height / 2.0; break;
                    case BGC_BITMAP_CB_CIRCLE_GRAPH_MIN_SIZE: width = 0.5 + MIN( graph->width, graph->height ) / 2.0; break;
                    case BGC_BITMAP_CB_CIRCLE_GRAPH_MAX_SIZE: width = 0.5 + MAX( graph->width, graph->height ) / 2.0; break;
                }
            }
            break;
    }

    x0 = r->x;
    y0 = r->y;
    sx = ( r->flags & BGC_B_HMIRROR ) ? -1 : 1;
    sy = ( r->flags & BGC_B_VMIRROR ) ? 1 : -1;
    c = bgc_cos_deg( r->angle );
    s = bgc_sin_deg( r->angle );

    switch ( cbox->shape ) {
        case BGC_BITMAP_CB_SHAPE_BOX:
        default:
            lef_x = scale_x * ( x - center_x );
            rig_x = scale_x * ( width - 1 ) + lef_x;
            top_y = scale_y * ( y - center_y );
            bot_y = scale_y * ( height - 1 ) + top_y;
            out[0] = ( lef_x * c + top_y * s ) * sx + x0;
            out[1] = ( lef_x * s - top_y * c ) * sy + y0;
            out[2] = ( rig_x * c + top_y * s ) * sx + x0;
            out[3] = ( rig_x * s - top_y * c ) * sy + y0;
            out[4] = ( rig_x * c + bot_y * s ) * sx + x0;
            out[5] = ( rig_x * s - bot_y * c ) * sy + y0;
            out[6] = ( lef_x * c + bot_y * s ) * sx + x0;
            out[7] = ( lef_x * s - bot_y * c ) * sy + y0;
            scale_resolution( out, 8, r->resolution );
            for ( i = 0; i < 8; i++ ) bgc_st_double( ( uint8_t * ) vertices + i * sizeof( double ), out[i] );
            break;

        case BGC_BITMAP_CB_SHAPE_CIRCLE:
            delta_x = scale_x * ( x - center_x );
            delta_y = scale_y * ( y - center_y );
            out[0] = ( c * delta_x + s * delta_y ) * sx + x0;
            out[1] = ( s * delta_x - c * delta_y ) * sy + y0;
            scale_resolution( out, 2, r->resolution );
            for ( i = 0; i < 2; i++ ) bgc_st_double( ( uint8_t * ) vertices + i * sizeof( double ), out[i] );
            if ( radius ) *radius = width * scale_x;
            break;
    }

    return 1;
}

int bgc_gfx_instance_region_out( bgc_instance * o, int64_t region ) {
    bgc_region bbox;
    bgc_graph * gr;
    int i;

    if ( region < 0 || region >= BGC_MAX_REGIONS || !o || !o->render ) return 0;
    if ( !( gr = bgc_gfx_instance_graph( o ) ) ) return 0;

    bgc_gfx_instance_get_bbox( o, gr, &bbox );

    if ( R( o )->ctype == BGC_C_SCROLL ) {
        uint64_t cnumber = ( uint64_t ) R( o )->cnumber;
        /* 64-bit mask: scroll numbers go beyond 31 */
        if ( !cnumber ) cnumber = ~( uint64_t ) 0;

        for ( i = 0; i < BGC_MAX_SCROLLS; i++ ) {
            if ( bgc_gfx_scrolls[i].active && ( cnumber & ( ( uint64_t ) 1 << i ) ) ) {
                bbox.x  -= bgc_gfx_scrolls[i].posx0;
                bbox.y  -= bgc_gfx_scrolls[i].posy0;
                bbox.x2 -= bgc_gfx_scrolls[i].posx0;
                bbox.y2 -= bgc_gfx_scrolls[i].posy0;
                break;
            }
        }
    }

    return bgc_gfx_region_is_out( &bgc_gfx_regions[region], &bbox );
}

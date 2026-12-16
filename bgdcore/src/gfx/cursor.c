/*
 *  Cursor del raton. Portado de libbginput/i_mouse.c (mouse_info / mouse_draw).
 *
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Licencia zlib, como el original.
 */
#include <bgdcore/bgdcore.h>
#include "gfx_priv.h"
#include "cursor_priv.h"
#include <string.h>

bgc_cursor bgc_gfx_cursor;

static bgc_graph * cursor_map = NULL;
static int64_t cursor_object = 0;

void bgc_gfx_cursor_reset( void ) {
    memset( &bgc_gfx_cursor, 0, sizeof bgc_gfx_cursor );
    bgc_gfx_cursor.z = -512;
    bgc_gfx_cursor.size = bgc_gfx_cursor.size_x = bgc_gfx_cursor.size_y = 100.0;
    bgc_gfx_cursor.center.x = bgc_gfx_cursor.center.y = BGC_POINT_UNDEFINED;
    bgc_gfx_cursor.alpha = bgc_gfx_cursor.color_r = bgc_gfx_cursor.color_g = bgc_gfx_cursor.color_b = 255;
    bgc_gfx_cursor.blendmode = BGC_BLEND_DISABLED;
}

static int cursor_info( void * what, bgc_region * clip, int64_t * z, int64_t * drawme ) {
    *z = bgc_gfx_cursor.z;
    cursor_map = ( bgc_gfx_cursor.graph > 0 ) ? bgc_gfx_bitmap_get( bgc_gfx_cursor.file, bgc_gfx_cursor.graph ) : NULL;
    if ( !cursor_map ) {
        *drawme = 0;
        return 0;
    }
    *drawme = 1;
    return 1;
}

static void cursor_draw( void * what, bgc_region * clip ) {
    const bgc_cursor * c = &bgc_gfx_cursor;
    const bgc_input_state * in = bgc_input_get_state();
    bgc_region region;
    bgc_rect map_clip_data, * map_clip = NULL;
    bgc_shader_parameters * params;
    double sizex, sizey;
    int64_t r;

    if ( !cursor_map ) return;

    r = c->region;
    if ( r < 0 || r >= BGC_MAX_REGIONS ) r = 0;
    region = bgc_gfx_regions[r];
    if ( clip ) bgc_gfx_region_union( &region, clip );

    if ( c->clip.w && c->clip.h ) {
        map_clip_data.x = c->clip.x;
        map_clip_data.y = c->clip.y;
        map_clip_data.w = c->clip.w;
        map_clip_data.h = c->clip.h;
        map_clip = &map_clip_data;
    }

    sizex = c->size_x;
    sizey = c->size_y;
    if ( sizex == 100.0 && sizey == 100.0 ) sizex = sizey = c->size;

    bgc_gfx_shader_activate( c->shader );
    params = c->shader_params;
    if ( params ) bgc_gfx_shader_apply_parameters( params );

    bgc_gfx_blit( NULL, &region, c->x ? *c->x : in->mouse.x, c->y ? *c->y : in->mouse.y, c->flags, c->angle, sizex, sizey,
                  c->center.x, c->center.y, cursor_map, map_clip, c->alpha, c->color_r, c->color_g, c->color_b,
                  c->blendmode, &bgc_gfx_cursor.custom_blendmode );
}

void bgc__gfx_cursor_init( void ) {
    bgc_gfx_cursor_reset();
    cursor_object = bgc_gfx_new_object( bgc_gfx_cursor.z, cursor_info, cursor_draw, NULL );
}

void bgc_gfx_cursor_register( void ) {
    if ( !cursor_object ) bgc__gfx_cursor_init();
}

void bgc__gfx_cursor_exit( void ) {
    if ( cursor_object ) bgc_gfx_destroy_object( cursor_object );
    cursor_object = 0;
    cursor_map = NULL;
}

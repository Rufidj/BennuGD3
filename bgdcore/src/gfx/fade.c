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

#include <bgdcore/gfx.h>
#include "gfx_priv.h"
#include <string.h>
#include <stdlib.h>

/* -------------------------------------------------------------------------- */

int bgc_gfx_fade_on = 0;
int bgc_gfx_fade_set = 0;

static int fade_to_r = 0;
static int fade_to_g = 0;
static int fade_to_b = 0;
static int fade_to_a = 0;

static double fade_pos_r = 0.0;
static double fade_pos_g = 0.0;
static double fade_pos_b = 0.0;
static double fade_pos_a = 0.0;

static int fade_time_pos;
static double fade_time_step;

int bgc_gfx_fade_region = 0;

/* -------------------------------------------------------------------------- */
/* duration = milliseconds                                                    */

void bgc_gfx_fade_init( int r, int g, int b, int a, int duration, int region ) {

    if ( ( int ) fade_pos_a == 0 ) fade_pos_r = fade_pos_g = fade_pos_b = 0.0;

    double  dif_r = ( double ) r - fade_pos_r,
            dif_g = ( double ) g - fade_pos_g,
            dif_b = ( double ) b - fade_pos_b,
            dif_a = ( double ) a - fade_pos_a;

    double max = MAX( ABS( dif_r ), MAX( ABS( dif_g ), MAX( ABS( dif_b ), ABS( dif_a ) ) ) );

    if ( ( int ) max > 0 ) fade_time_step = duration / max; else fade_time_step = 0.0;

    fade_time_pos = SDL_GetTicks();

    fade_to_r = r;
    fade_to_g = g;
    fade_to_b = b;
    fade_to_a = a;

    bgc_gfx_fade_on = 1;

    bgc_gfx_fade_region = region;

    bgc_gfx_state.fade_info.fading = 1;
}

/* -------------------------------------------------------------------------- */

static void gr_fade_step() {
    double delta;
    int currtime = SDL_GetTicks();

    if ( bgc_gfx_fade_on ) {
        bgc_gfx_fade_set = 1;
        bgc_gfx_state.fade_info.fading = 1;

        if ( bgc__gfx_hold() ) fade_time_pos = currtime;

        if ( fade_time_step == 0.0 ) {
            fade_pos_r = fade_to_r;
            fade_pos_g = fade_to_g;
            fade_pos_b = fade_to_b;
            fade_pos_a = fade_to_a;

        } else if ( ( delta = ( currtime - fade_time_pos ) / fade_time_step ) != 0 ) {
            if ( fade_pos_r < fade_to_r ) {
                fade_pos_r = fade_pos_r + delta; if ( fade_pos_r > fade_to_r ) fade_pos_r = fade_to_r;
            } else if ( fade_pos_r > fade_to_r ) {
                fade_pos_r = fade_pos_r - delta; if ( fade_pos_r < fade_to_r ) fade_pos_r = fade_to_r;
            }
            if ( fade_pos_g < fade_to_g ) {
                fade_pos_g = fade_pos_g + delta; if ( fade_pos_g > fade_to_g ) fade_pos_g = fade_to_g;
            } else if ( fade_pos_g > fade_to_g ) {
                fade_pos_g = fade_pos_g - delta; if ( fade_pos_g < fade_to_g ) fade_pos_g = fade_to_g;
            }
            if ( fade_pos_b < fade_to_b ) {
                fade_pos_b = fade_pos_b + delta; if ( fade_pos_b > fade_to_b ) fade_pos_b = fade_to_b;
            } else if ( fade_pos_b > fade_to_b ) {
                fade_pos_b = fade_pos_b - delta; if ( fade_pos_b < fade_to_b ) fade_pos_b = fade_to_b;
            }
            if ( fade_pos_a < fade_to_a ) {
                fade_pos_a = fade_pos_a + delta; if ( fade_pos_a > fade_to_a ) fade_pos_a = fade_to_a;
            } else if ( fade_pos_a > fade_to_a ) {
                fade_pos_a = fade_pos_a - delta; if ( fade_pos_a < fade_to_a ) fade_pos_a = fade_to_a;
            }
            fade_time_pos = currtime;

        }
    }

    if ( bgc_gfx_fade_set ) {
        bgc_region * region = bgc_gfx_region_get( bgc_gfx_fade_region );

#ifdef BGC_GFX_SDL_RENDERER
        SDL_RenderSetClipRect( bgc_gfx_gRenderer, NULL );
#else
        GPU_UnsetClip( bgc_gfx_gRenderer );
#endif
        if ( !bgc_gfx_fade_on && ( int ) fade_pos_a == 0 ) bgc_gfx_fade_set = 0;

        bgc_gfx_shader_deactivate();

#ifdef BGC_GFX_SDL_RENDERER
        SDL_SetRenderDrawBlendMode( bgc_gfx_gRenderer, SDL_BLENDMODE_BLEND );
        SDL_SetRenderDrawColor( bgc_gfx_gRenderer, fade_pos_r, fade_pos_g, fade_pos_b, fade_pos_a );

        SDL_Rect r;
        if ( region ) {
            r.x = region->x;
            r.y = region->y;
            r.w = region->x2 - region->x + 1;
            r.h = region->y2 - region->y + 1;
        }

        SDL_RenderFillRect( bgc_gfx_gRenderer, !region ? NULL : &r );
#endif
#ifdef BGC_GFX_SDL_GPU
        SDL_Color color;
        color.r = fade_pos_r; color.g = fade_pos_g; color.b = fade_pos_b; color.a = fade_pos_a;

        GPU_SetShapeBlending( GPU_TRUE );
        if ( region )   GPU_RectangleFilled( bgc_gfx_gRenderer, region->x, region->y, region->x2 + 1, region->y2 + 1, color );
        else            GPU_RectangleFilled( bgc_gfx_gRenderer, 0.0, 0.0, bgc_gfx_gRenderer->w, bgc_gfx_gRenderer->h, color );
        GPU_SetShapeBlending( GPU_FALSE );
#endif

        if ( ( int ) fade_pos_r == fade_to_r && ( int ) fade_pos_g == fade_to_g && ( int ) fade_pos_b == fade_to_b && ( int ) fade_pos_a == fade_to_a ) {
            bgc_gfx_state.fade_info.fading = 0;
            bgc_gfx_fade_on = 0;
        }
    }
}

/* --------------------------------------------------------------------------- */

static int __gr_fade_info( void * what, bgc_region * bbox, int64_t * z, int64_t * drawme ) {
    * drawme = ( bgc_gfx_fade_on || bgc_gfx_fade_set );
    return 0;
}

/* --------------------------------------------------------------------------- */

static void __gr_fade_draw( void * what, bgc_region * clip ) {
    gr_fade_step();
}

/* --------------------------------------------------------------------------- */

void bgc_gfx_fade_initalize() {
    bgc_gfx_new_object(  INT64_MIN + 1, ( bgc_obj_info * ) __gr_fade_info, ( bgc_obj_draw * ) __gr_fade_draw, ( void * ) 0 );
}

/* --------------------------------------------------------------------------- */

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

#ifndef __G_DRAW_H
#define __G_DRAW_H

#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

#include <bgdcore/gfx/base.h>

BGC_BEGIN_DECLS

/* --------------------------------------------------------------------------- */

BGC_API extern int64_t bgc_gfx_drawing_blend_mode;
BGC_API extern bgc_custom_blendmode bgc_gfx_drawing_custom_blendmode;

BGC_API extern uint8_t bgc_gfx_drawing_color_r;
BGC_API extern uint8_t bgc_gfx_drawing_color_g;
BGC_API extern uint8_t bgc_gfx_drawing_color_b;
BGC_API extern uint8_t bgc_gfx_drawing_color_a;

BGC_API extern float bgc_gfx_drawing_thickness;

/* --------------------------------------------------------------------------- */

BGC_API void bgc_gfx_draw_point( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y );
BGC_API void bgc_gfx_draw_line( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t x2, int64_t y2 );
BGC_API void bgc_gfx_draw_rectangle( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t w, int64_t h );
BGC_API void bgc_gfx_draw_rectangle_filled( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t w, int64_t h );
#if ENABLE_MULTIDRAW
BGC_API void bgc_gfx_draw_points( bgc_graph * dest, bgc_region * clip, int64_t count, bgc_point * points );
BGC_API void bgc_gfx_draw_lines( bgc_graph * dest, bgc_region * clip, int64_t count, bgc_point * points );
BGC_API void bgc_gfx_draw_rectangles( bgc_graph * dest, bgc_region * clip, int64_t count, bgc_irect * rects );
BGC_API void bgc_gfx_draw_rectangles_filled( bgc_graph * dest, bgc_region * clip, int64_t count, bgc_irect * rects );
#endif
BGC_API void bgc_gfx_draw_circle( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t r, int64_t * cache_size, void ** cache );
BGC_API void bgc_gfx_draw_circle_filled( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t r, int64_t * cache_size, void ** cache );
BGC_API void bgc_gfx_draw_bezier( bgc_graph * dest, bgc_region * clip, int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t x3, int64_t y3, int64_t x4, int64_t y4, int64_t level, int64_t * cache_size, void ** cache );

#ifdef BGC_GFX_SDL_GPU
BGC_API void bgc_gfx_draw_arc( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t r, int64_t start_angle, int64_t end_angle );
BGC_API void bgc_gfx_draw_arc_filled( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t r, int64_t start_angle, int64_t end_angle );
BGC_API void bgc_gfx_draw_ellipse( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t rx, int64_t ry, int64_t degrees );
BGC_API void bgc_gfx_draw_ellipse_filled( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t rx, int64_t ry, int64_t degrees );
BGC_API void bgc_gfx_draw_sector( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t inner_radius, int64_t outer_radius, int64_t start_angle, int64_t end_angle );
BGC_API void bgc_gfx_draw_sector_filled( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t inner_radius, int64_t outer_radius, int64_t start_angle, int64_t end_angle );
BGC_API void bgc_gfx_draw_triangle( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t x2, int64_t y2, int64_t x3, int64_t y3 );
BGC_API void bgc_gfx_draw_triangle_filled( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t x2, int64_t y2, int64_t x3, int64_t y3 );
BGC_API void bgc_gfx_draw_rectangle_round( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t x2, int64_t y2, int64_t r );
BGC_API void bgc_gfx_draw_rectangle_round_filled( bgc_graph * dest, bgc_region * clip, int64_t x, int64_t y, int64_t x2, int64_t y2, int64_t r );
BGC_API void bgc_gfx_draw_polygon( bgc_graph * dest, bgc_region * clip, int nun_vertices, float * vertices );
BGC_API void bgc_gfx_draw_polygon_filled( bgc_graph * dest, bgc_region * clip, int nun_vertices, float * vertices );
BGC_API void bgc_gfx_draw_polyline( bgc_graph * dest, bgc_region * clip, int nun_vertices, float * vertices, int close_loop );
#endif

/* --------------------------------------------------------------------------- */

BGC_END_DECLS

#endif

/*
 *  Objetos de dibujo: primitivas que persisten en pantalla y se redibujan cada frame ordenadas por z (m_draw.c de BGD2).
 *  Capturan al crearse el estado de dibujo actual (color, blend, grosor) y bgc_gfx_drawing_z.
 *  Para dibujar una sola vez sobre un grafico estan las funciones bgc_gfx_draw_* (gfx/draw.h).
 */
#ifndef BGC_GFX_DRAWOBJ_H
#define BGC_GFX_DRAWOBJ_H

#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/config.h>
#include <bgdcore/gfx/blend.h>
#include <bgdcore/gfx/base.h>

BGC_BEGIN_DECLS

typedef struct bgc_drawing bgc_drawing;

/* z de los objetos que se creen a partir de ahora */
BGC_API extern int64_t bgc_gfx_drawing_z;

/* Creacion. Devuelven NULL si no hay memoria. Los puntos finales son absolutos. */
BGC_API bgc_drawing * bgc_gfx_drawing_point( int64_t x, int64_t y );
BGC_API bgc_drawing * bgc_gfx_drawing_line( int64_t x1, int64_t y1, int64_t x2, int64_t y2 );
BGC_API bgc_drawing * bgc_gfx_drawing_rectangle( int64_t x, int64_t y, int64_t w, int64_t h );
BGC_API bgc_drawing * bgc_gfx_drawing_rectangle_filled( int64_t x, int64_t y, int64_t w, int64_t h );
BGC_API bgc_drawing * bgc_gfx_drawing_circle( int64_t x, int64_t y, int64_t radius );
BGC_API bgc_drawing * bgc_gfx_drawing_circle_filled( int64_t x, int64_t y, int64_t radius );
BGC_API bgc_drawing * bgc_gfx_drawing_bezier( int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t x3, int64_t y3,
                                              int64_t x4, int64_t y4, int64_t level );
#if ENABLE_MULTIDRAW
/* Varias primitivas en un objeto. El array es del llamador: no se copia, debe vivir mientras exista el objeto y mover lo modifica.
 * bgc_point y bgc_irect son enteros de 32 bits. `lines` une los puntos consecutivos. La posicion del objeto es la del primer elemento. */
BGC_API bgc_drawing * bgc_gfx_drawing_points( int64_t count, bgc_point * points );
BGC_API bgc_drawing * bgc_gfx_drawing_lines( int64_t count, bgc_point * points );
BGC_API bgc_drawing * bgc_gfx_drawing_rectangles( int64_t count, bgc_irect * rects );
BGC_API bgc_drawing * bgc_gfx_drawing_rectangles_filled( int64_t count, bgc_irect * rects );
#endif
#ifdef BGC_GFX_SDL_GPU
BGC_API bgc_drawing * bgc_gfx_drawing_arc( int64_t x, int64_t y, int64_t radius, int64_t start_angle, int64_t end_angle );
BGC_API bgc_drawing * bgc_gfx_drawing_arc_filled( int64_t x, int64_t y, int64_t radius, int64_t start_angle, int64_t end_angle );
BGC_API bgc_drawing * bgc_gfx_drawing_ellipse( int64_t x, int64_t y, int64_t rx, int64_t ry, int64_t degrees );
BGC_API bgc_drawing * bgc_gfx_drawing_ellipse_filled( int64_t x, int64_t y, int64_t rx, int64_t ry, int64_t degrees );
BGC_API bgc_drawing * bgc_gfx_drawing_sector( int64_t x, int64_t y, int64_t inner_radius, int64_t outer_radius, int64_t start_angle, int64_t end_angle );
BGC_API bgc_drawing * bgc_gfx_drawing_sector_filled( int64_t x, int64_t y, int64_t inner_radius, int64_t outer_radius, int64_t start_angle, int64_t end_angle );
BGC_API bgc_drawing * bgc_gfx_drawing_triangle( int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t x3, int64_t y3 );
BGC_API bgc_drawing * bgc_gfx_drawing_triangle_filled( int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t x3, int64_t y3 );
BGC_API bgc_drawing * bgc_gfx_drawing_rectangle_round( int64_t x, int64_t y, int64_t w, int64_t h, int64_t radius );
BGC_API bgc_drawing * bgc_gfx_drawing_rectangle_round_filled( int64_t x, int64_t y, int64_t w, int64_t h, int64_t radius );
/* `vertices` (x,y por vertice) es del llamador: no se copia y debe vivir mientras exista el objeto. mover lo modifica. */
BGC_API bgc_drawing * bgc_gfx_drawing_polygon( int64_t num_vertices, float * vertices );
BGC_API bgc_drawing * bgc_gfx_drawing_polygon_filled( int64_t num_vertices, float * vertices );
BGC_API bgc_drawing * bgc_gfx_drawing_polyline( int64_t num_vertices, float * vertices, int64_t close_loop );
#endif

BGC_API void bgc_gfx_drawing_destroy( bgc_drawing * d );        /* NULL no hace nada */
BGC_API void bgc_gfx_drawing_destroy_all( void );
/* Lleva el primer punto a (x, y) y el resto de la figura con el. */
BGC_API void bgc_gfx_drawing_move( bgc_drawing * d, int64_t x, int64_t y );
BGC_API void bgc_gfx_drawing_get_position( const bgc_drawing * d, int64_t * x, int64_t * y, int64_t * z );
BGC_API void bgc_gfx_drawing_set_z( bgc_drawing * d, int64_t z );
BGC_API void bgc_gfx_drawing_set_color( bgc_drawing * d, uint8_t r, uint8_t g, uint8_t b, uint8_t a );
BGC_API void bgc_gfx_drawing_set_blend_mode( bgc_drawing * d, int64_t blend_mode );
BGC_API void bgc_gfx_drawing_set_custom_blend( bgc_drawing * d, const bgc_custom_blendmode * custom );  /* pone BGC_BLEND_CUSTOM */
BGC_API float bgc_gfx_drawing_set_thickness( bgc_drawing * d, float thickness );   /* devuelve el anterior */
BGC_API float bgc_gfx_drawing_get_thickness( const bgc_drawing * d );

BGC_END_DECLS

#endif

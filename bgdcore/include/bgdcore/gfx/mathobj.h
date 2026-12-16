/*
 *  Geometria de objetos en pantalla (libmod_gfx/m_mathgfx.c): avanzar, angulo y distancia entre objetos, y posicion en
 *  pantalla de puntos y cajas de colision del grafico de un objeto. Los objetos necesitan componente de render.
 */
#ifndef BGC_GFX_MATHOBJ_H
#define BGC_GFX_MATHOBJ_H

#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/gfx/bitmap.h>

BGC_BEGIN_DECLS

BGC_API void    bgc_gfx_advance( bgc_instance * o, double distance );                     /* en la direccion de su angulo */
BGC_API void    bgc_gfx_xadvance( bgc_instance * o, int64_t angle, double distance );
BGC_API int64_t bgc_gfx_get_angle( const bgc_instance * a, const bgc_instance * b );        /* milesimas de grado; -1 si no se puede */
/* Distancia entre dos instancias. -1.0 si no se puede. */
BGC_API double  bgc_gfx_get_distance( bgc_instance * a, bgc_instance * b );

/* Posicion en pantalla del punto (px, py) del grafico del objeto. 1 si se calcula, 0 si no hay grafico. */
BGC_API int bgc_gfx_get_real_point( bgc_instance * o, double px, double py, double * x, double * y );
/* Idem para el punto de control `index`. Si el punto no esta definido devuelve la posicion del objeto. */
BGC_API int bgc_gfx_get_real_cpoint( bgc_instance * o, int64_t index, double * x, double * y );

/* Vertices en pantalla de la caja `code` del grafico (NULL = grafico del objeto); code -1 = caja virtual del objeto.
 * Caja rectangular: 8 doubles (4 vertices). Circulo: 2 doubles (centro) y *radius. 1 bien, 0 si no existe. */
BGC_API int bgc_gfx_get_real_box_vertex( bgc_instance * o, bgc_graph * graph, int64_t code, double * vertices, int64_t * radius );

/* REGION_OUT: 1 si la caja del grafico del objeto queda fuera de la region (en un objeto de scroll, ajustada al primer
 * scroll activo de su cnumber). 0 si esta dentro, o si no hay grafico o la region no existe. */
BGC_API int bgc_gfx_instance_region_out( bgc_instance * o, int64_t region );

BGC_END_DECLS

#endif

/*
 * libbgdcore - geometria 2D pura (doubles). Extraida de libmod_misc/m_math.c de BGD2.
 * Los puntos de salida solo se escriben si hay interseccion (segun el valor devuelto).
 */
#ifndef BGDCORE_GEOMETRY_H
#define BGDCORE_GEOMETRY_H

#include <bgdcore/export.h>

BGC_BEGIN_DECLS

/* Circulo-circulo. Devuelve 0, 1 (tangentes: solo ix1,iy1) o 2 intersecciones. Circulos concentricos: 0. */
BGC_API int bgc_intersect_circle_circle(double cx1, double cy1, double r1, double cx2, double cy2, double r2,
                                        double *ix1, double *iy1, double *ix2, double *iy2);

/* Segmento (x1,y1)-(x2,y2) con segmento (x3,y3)-(x4,y4). Devuelve 1 si se cortan (punto en ix,iy), 0 si no
 * (incluye paralelos y colineales). */
BGC_API int bgc_intersect_segment_segment(double x1, double y1, double x2, double y2, double x3, double y3,
                                          double x4, double y4, double *ix, double *iy);

/* Segmento con circulo. Devuelve 0, 1 o 2 puntos (xa,ya) y (xb,yb). */
BGC_API int bgc_intersect_segment_circle(double x1, double y1, double x2, double y2, double cx, double cy, double r,
                                         double *xa, double *ya, double *xb, double *yb);

/* Paralela a la recta (x1,y1)-(x2,y2) por el punto (px,py): devuelve el segmento (x4,y4)-(x5,y5) y la distancia
 * entre rectas. Recta degenerada: devuelve el segmento original y 0. */
BGC_API double bgc_parallel_through_point(double x1, double y1, double x2, double y2, double px, double py,
                                          double *x4, double *y4, double *x5, double *y5);

/* Proyeccion ortogonal de (px,py) sobre la recta (x1,y1)-(x2,y2): devuelve la distancia y el pie (projx,projy). */
BGC_API double bgc_orthogonal_projection(double x1, double y1, double x2, double y2, double px, double py,
                                         double *projx, double *projy);

BGC_END_DECLS

#endif

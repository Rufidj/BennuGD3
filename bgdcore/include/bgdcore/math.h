/*
 * libbgdcore - utilidades matematicas de BennuGD (las de libmod_misc que la biblioteca de C no tiene o define distinto).
 * Angulos en milesimas de grado, como en todo el motor. Para seno y coseno por tabla ver <bgdcore/fmath.h>; para
 * intersecciones y proyecciones, <bgdcore/geometry.h>. Las funciones estandar de <math.h> se pueden seguir usando.
 */
#ifndef BGDCORE_MATH_H
#define BGDCORE_MATH_H

#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

/* ---- angulos ---- */
BGC_API double  bgc_tan_deg(int64_t angle);                  /* infinito (con signo) cuando el coseno es 0 */
BGC_API double  bgc_acos_deg(double v);                      /* resultado en milesimas de grado */
BGC_API double  bgc_asin_deg(double v);
BGC_API double  bgc_atan_deg(double v);
BGC_API double  bgc_atan2_deg(double y, double x);
BGC_API double  bgc_rad_from_deg(int64_t angle);             /* RAD: milesimas de grado -> radianes */
BGC_API int64_t bgc_deg_from_rad(double rad);                /* DEG: radianes -> milesimas de grado (trunca) */
BGC_API int64_t bgc_near_angle(int64_t angle, int64_t dest, int64_t step);   /* acerca por el camino corto, [0,360000) */

/* ---- puntos (y hacia abajo, como la pantalla) ---- */
BGC_API int64_t bgc_point_angle(double x1, double y1, double x2, double y2);   /* FGET_ANGLE */
BGC_API double  bgc_point_distance(double x1, double y1, double x2, double y2);
BGC_API double  bgc_magnitude(double dx, double dy);
BGC_API double  bgc_distx(int64_t angle, double distance);
BGC_API double  bgc_disty(int64_t angle, double distance);

/* ---- rangos ---- */
BGC_API double  bgc_clamp(double value, double lo, double hi);        /* como CLAMP: no ordena los limites */
BGC_API int64_t bgc_clamp_int(int64_t value, int64_t lo, int64_t hi);
BGC_API int     bgc_between(double value, double lim1, double lim2);  /* limites en cualquier orden */
BGC_API int     bgc_between_int(int64_t value, int64_t lim1, int64_t lim2);
BGC_API int     bgc_range_check(double value, double lim1, double lim2);      /* -1 debajo, 0 dentro, 1 encima */
BGC_API int     bgc_range_check_int(int64_t value, int64_t lim1, int64_t lim2);
BGC_API double  bgc_towards(double from, double to, double step);     /* avanza hacia `to` sin pasarse; el signo de step se ignora */
BGC_API int64_t bgc_towards_int(int64_t from, int64_t to, int64_t step);
BGC_API int64_t bgc_wrap_int(int64_t value, int64_t lim1, int64_t lim2);      /* envuelve en [min,max] (un solo giro hacia abajo) */
BGC_API double  bgc_lerp(double x, double y, double a);
BGC_API double  bgc_inverse_lerp(double x, double y, double value);
BGC_API double  bgc_remap(double value, double from_lo, double from_hi, double to_lo, double to_hi);
/* division entera como REMAP de BGD2; si from_lo == from_hi devuelve to_lo */
BGC_API int64_t bgc_remap_int(int64_t value, int64_t from_lo, int64_t from_hi, int64_t to_lo, int64_t to_hi);
BGC_API double  bgc_normalize(double value, double low, double high);         /* (value-low)/(high-low) */

/* ---- varios ---- */
BGC_API double  bgc_modulus(double a, double b);   /* fmod; si sale negativo, + b */
BGC_API double  bgc_sign(double v);
BGC_API int64_t bgc_sign_int(int64_t v);
BGC_API double  bgc_frac(double v);                /* v - floor(v): siempre en [0,1) */
BGC_API double  bgc_decimal(double v);             /* v - trunc(v): conserva el signo */

BGC_END_DECLS

#endif

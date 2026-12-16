/*
 * libbgdcore - trigonometria por tabla con los angulos de Bennu (milesimas de grado: 360000 = vuelta).
 * Resultados identicos a cos_deg/sin_deg de BGD2 (test diferencial).
 */
#ifndef BGDCORE_FMATH_H
#define BGDCORE_FMATH_H

#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

#define BGC_PI 3.14159265358979323846

/* La tabla de 90001 doubles se calcula en el primer uso (o en bgc_fmath_init). No es thread-safe en ese primer uso. */
BGC_API void   bgc_fmath_init(void);
BGC_API double bgc_cos_deg(int64_t angle_thousandths);
BGC_API double bgc_sin_deg(int64_t angle_thousandths);

BGC_END_DECLS

#endif

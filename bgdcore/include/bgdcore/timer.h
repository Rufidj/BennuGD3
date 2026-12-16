/*
 *  Los 10 timers globales de BGD2 (TIMER[0..9], en centesimas de segundo). Avanzan solos al completarse cada frame del
 *  dispatcher (BGC_INIT_PLATFORM), se congelan con el sistema en pausa, y escribir en ellos fija su nuevo valor.
 */
#ifndef BGC_TIMER_H
#define BGC_TIMER_H

#include <stdint.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

#define BGC_MAX_TIMERS 10

BGC_API extern int64_t bgc_timers[BGC_MAX_TIMERS];
BGC_API extern int     bgc_timers_hold;          /* != 0: congelados (p.ej. consola del depurador) */

/* Milisegundos desde que arranco el motor (el reloj de los timers). */
BGC_API int64_t bgc_ticks( void );

/* Usa `array` (BGC_MAX_TIMERS valores) en lugar de bgc_timers: la capa BGD le pasa la variable global TIMER[] del DCB para
 * que el motor la lea y escriba sin copias. NULL vuelve a bgc_timers. */
BGC_API void bgc_timers_bind( int64_t *array );

BGC_API void bgc_timers_reset( void );
BGC_API void bgc_timers_advance( void );

BGC_END_DECLS

#endif

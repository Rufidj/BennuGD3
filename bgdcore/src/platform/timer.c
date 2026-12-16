/*
 *  Timers globales. Portado de libmod_misc/m_time.c.
 *
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Licencia zlib, como el original.
 */
#include <bgdcore/timer.h>
#include <bgdcore/instance.h>
#include <SDL.h>
#include <string.h>

int64_t bgc_timers[BGC_MAX_TIMERS];
int bgc_timers_hold = 0;
static int64_t *tm = bgc_timers;      /* los timers en uso: bgc_timers o los enlazados por la capa BGD */

int64_t bgc_ticks( void ) { return ( int64_t ) SDL_GetTicks(); }

void bgc_timers_bind( int64_t *array ) { tm = array ? array : bgc_timers; }

static int64_t initial_tick[BGC_MAX_TIMERS];
static int64_t last_value[BGC_MAX_TIMERS];
static int64_t last_tick;

void bgc_timers_reset( void ) {
    int i;
    for ( i = 0; i < BGC_MAX_TIMERS; i++ ) {
        tm[i] = 0;
        initial_tick[i] = 0;
        last_value[i] = -1;             /* fuerza a tomar el origen en el primer avance */
    }
    last_tick = 0;
    bgc_timers_hold = 0;
}

void bgc_timers_advance( void ) {
    int64_t now = bgc_ticks();
    int i;

    if ( bgc_system_paused() || bgc_timers_hold ) {
        for ( i = 0; i < BGC_MAX_TIMERS; i++ ) initial_tick[i] += now - last_tick;
    } else {
        for ( i = 0; i < BGC_MAX_TIMERS; i++ ) {
            if ( tm[i] != last_value[i] ) initial_tick[i] = now - ( tm[i] * 10 );
            last_value[i] = tm[i] = ( now - initial_tick[i] ) / 10;
        }
    }
    last_tick = now;
}

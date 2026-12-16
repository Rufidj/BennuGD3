/*
 * mod_example: plantilla de modulo para BGD3. Copiala y renombrala.
 *
 * Reglas para que tu modulo siga funcionando entre versiones de BGD3 sin recompilar:
 *   - Usa SOLO la interfaz publica: fixups por NOMBRE (el .dcb entrega el offset de cada variable), LOCINT64/GLOINT64,
 *     DLSYSFUNCS con `INSTANCE * my, int64_t * params`, y los HOOK. No leas estructuras internas del core
 *     (BGD_INSTANCE(i)->h, bgc_render...): atan el modulo al layout y exigen recompilar en cada version.
 *   - Declara la politica BGD_ABI_EXPORT_COMPATIBLE: carga si el BGD tiene la misma API mayor y una menor >= la tuya.
 *     Si necesitas estructuras internas usa BGD_ABI_EXPORT_EXACT (carga solo con el mismo BGD_INTERNAL_ABI).
 */
#include <stdint.h>

#include "bgddl.h"
#include "dlvaracc.h"

BGD_ABI_EXPORT_COMPATIBLE

/* --------------------------------------------------------------------------- */
/* Variables que el modulo declara (en libmod_example_exports.h) y que el interprete localiza por nombre.
   El orden de esta tabla es el de los indices del enum. */

enum { EXAMPLE_COUNTER = 0 };       /* local de cada proceso */
enum { EXAMPLE_CALLS = 0 };         /* global */

DLVARFIXUP __bgdexport( libmod_example, locals_fixup )[] = {
    { "example_counter" , NULL, -1, -1 },
    { NULL              , NULL, -1, -1 }
};

DLVARFIXUP __bgdexport( libmod_example, globals_fixup )[] = {
    { "example_info.calls"  , NULL, -1, -1 },
    { NULL                  , NULL, -1, -1 }
};

/* --------------------------------------------------------------------------- */
/* Funciones: reciben el proceso que llama y sus parametros (todos int64_t). Devuelven int64_t. */

static int64_t libmod_example_add( INSTANCE * my, int64_t * params ) {
    GLOINT64( libmod_example, EXAMPLE_CALLS )++;
    return params[0] + params[1];
}

/* suma `n` al contador del proceso que llama (local por fixup) y lo devuelve */
static int64_t libmod_example_bump( INSTANCE * my, int64_t * params ) {
    GLOINT64( libmod_example, EXAMPLE_CALLS )++;
    return LOCINT64( libmod_example, my, EXAMPLE_COUNTER ) += params[0];
}

/* Un error de ejecucion desde un modulo: bgc_rt_error_raise (libbgdcore) lo registra (ERROR_CODE() / ERROR_MESSAGE()) y lo deja pendiente; la funcion
   vuelve con un valor neutro y el interprete lo trata justo despues de la llamada: handler del proceso (ONERROR: / ON ERROR ...) o fatal.
   Ver docs/bgd3/ONERROR.md. */
extern int bgc_rt_error_raise( int64_t code, const char * message );

static int64_t libmod_example_fail( INSTANCE * my, int64_t * params ) {
    ( void ) my;
    bgc_rt_error_raise( params[0], "EXAMPLE_FAIL: error requested by the program" );
    return 0;
}

/* --------------------------------------------------------------------------- */
/* Gancho por frame (prioridad alta = antes). Cuenta los frames en la global. */

static void example_frame( void ) {
    GLOINT64( libmod_example, EXAMPLE_CALLS ) += 1000;
}

HOOK __bgdexport( libmod_example, handler_hooks )[] = {
    { 100, example_frame },
    {   0, NULL          }
};

#include "libmod_example_exports.h"

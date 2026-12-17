/*
 * bgd2x.h - lo que comparten los modulos traidos de BennuGD2 (libmod_3d aparte): libmod_netx, libmod_video, libmod_extra.
 *
 * Son modulos de terceros (no van en libbgdmod ni tocan el core). Cada uno se compila dos veces:
 *   - mod_<x>       para bgd3i: envoltorios `int64_t f( INSTANCE * my, int64_t * params )` contra bgdrtm (como libmod_example);
 *   - <x>native     para `bgd3c -t c`: el MISMO .c con BGDN_NATIVE, contra libbgd3core solo (bgdcore/native_compat.h:
 *                   INSTANCE = bgc_instance, cadenas = punteros). El .bgdn del modulo llama a cada envoltorio con @wrap
 *                   (lo genera gen_native_wrap.py).
 */
#ifndef BGD2X_H
#define BGD2X_H

#include <stdint.h>

#ifdef BGDN_NATIVE
#include <bgdcore/native_compat.h>
#define __bgdexport( m, a )     m##_##a
#define BGD_ABI_EXPORT_COMPATIBLE
#define BGD_ABI_EXPORT_EXACT
#else
#include "bgddl.h"
#include "xstrings.h"
#endif

#endif

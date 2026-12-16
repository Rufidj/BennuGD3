/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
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

#ifndef __BGDDL_H
#define __BGDDL_H

#include <stdio.h>

/* --------------------------------------------------------------------------- */

#ifndef __BGDC__
  #if defined(WIN32) && !defined( __STATIC__ )
    #define DLLEXPORT   __declspec(dllexport)
    #define DLLIMPORT   __declspec(dllimport)
  #else
    #define DLLEXPORT
    #define DLLIMPORT
  #endif
#endif

/* --------------------------------------------------------------------------- */

#ifdef __BGDC__
#define FUNC(a,b,c,d)     { a, b, c, NULL }
#else
#define FUNC(a,b,c,d)     { a, b, c, d }
#endif

/* --------------------------------------------------------------------------- */

/* Politicas de ABI de modulos y librerias.
 *
 * Cada libreria dinamica exporta `bgd_abi` (struct bgd_abi_info) y el cargador decide con la politica que declara:
 *
 *  BGD_ABI_EXACT       el modulo usa estructuras internas del core (BGD_INSTANCE()->h, bgc_render, bgc_header...).
 *                      Solo carga si BGD_INTERNAL_ABI del interprete es IGUAL. Es lo que usan los modulos oficiales.
 *  BGD_ABI_COMPATIBLE  el modulo usa solo la interfaz publica (fixups por nombre, LOCxxx y GLOxxx, DLSYSFUNCS, HOOK, INSTANCE *).
 *                      Carga si BGD_API_MAJOR es IGUAL y BGD_API_MINOR del interprete es MAYOR O IGUAL al del modulo
 *                      (el minor sube al AÑADIR a la interfaz; el major, al romperla).
 *
 * Una libreria que no exporta `bgd_abi` (las de BGD2) se rechaza. Ver docs/bgd3/CAPAS.md ("Politica de ABI"). */
#define BGD_INTERNAL_ABI    1       /* layout de INSTANCE, bgc_header, bgc_render, DLVARFIXUP...: subir al cambiarlos */
#define BGD_API_MAJOR       1       /* interfaz publica de modulos: subir si se ROMPE algo */
#define BGD_API_MINOR       0       /* subir si se AÑADE algo (funciones de libbgdrtm, hooks...) */

#define BGD_ABI_EXACT       1
#define BGD_ABI_COMPATIBLE  2

typedef struct bgd_abi_info {
    int policy;                     /* BGD_ABI_EXACT o BGD_ABI_COMPATIBLE */
    int a;                          /* EXACT: BGD_INTERNAL_ABI ; COMPATIBLE: BGD_API_MAJOR */
    int b;                          /* EXACT: 0                ; COMPATIBLE: BGD_API_MINOR */
} bgd_abi_info;

#if defined(_WIN32) && !defined(__STATIC__)
#define BGD_ABI_DECL        __declspec(dllexport)
#else
#define BGD_ABI_DECL
#endif
#if defined(__STATIC__)
/* compilacion estatica: no hay dlopen y todos los modulos van en el mismo ejecutable (un solo bgd_abi chocaria) */
#define BGD_ABI_EXPORT_EXACT
#define BGD_ABI_EXPORT_COMPATIBLE
#else
#define BGD_ABI_EXPORT_EXACT        BGD_ABI_DECL const bgd_abi_info bgd_abi = { BGD_ABI_EXACT, BGD_INTERNAL_ABI, 0 };
#define BGD_ABI_EXPORT_COMPATIBLE   BGD_ABI_DECL const bgd_abi_info bgd_abi = { BGD_ABI_COMPATIBLE, BGD_API_MAJOR, BGD_API_MINOR };
#endif

/* Decide si el modulo `m` puede cargarse; devuelve NULL si si, o un mensaje de rechazo. */
static const char * bgd_abi_check( const bgd_abi_info * m ) {
    static char msg[160];
    if ( !m ) return "no bgd_abi (not a BGD3 library)";
    if ( m->policy == BGD_ABI_EXACT ) {
        if ( m->a == BGD_INTERNAL_ABI && m->b == 0 ) return NULL;
        snprintf( msg, sizeof( msg ), "built for internal ABI %d, this BGD is %d (recompile it)", m->a, BGD_INTERNAL_ABI );
        return msg;
    }
    if ( m->policy == BGD_ABI_COMPATIBLE ) {
        if ( m->a == BGD_API_MAJOR && BGD_API_MINOR >= m->b ) return NULL;
        snprintf( msg, sizeof( msg ), "needs API %d.%d, this BGD provides %d.%d", m->a, m->b, BGD_API_MAJOR, BGD_API_MINOR );
        return msg;
    }
    return "unknown ABI policy";
}

#define __bgdexport(m,a)    m##_##a
#define __bgdexport_ifdef(d,m,a)    m##_##a

/* --------------------------------------------------------------------------- */

/*
 *  ENDIANESS TRICKS
 */

#include "arrange.h"

#include <typedef_st.h>
#include <instance_st.h>
#include <sysprocs_st.h>

#include <commons_defs.h>

/* --------------------------------------------------------------------------- */

typedef struct {
    char * var;
    void * data_offset;
    int64_t size;
    int64_t elements;
} DLVARFIXUP;

typedef struct {
    char * name;
    char * paramtypes;
    int64_t type;
    void * func;
} DLSYSFUNCS;

typedef struct {
    char * name;
    BASETYPE type;
    int64_t code;
} DLCONSTANT;

/* --------------------------------------------------------------------------- */

#endif

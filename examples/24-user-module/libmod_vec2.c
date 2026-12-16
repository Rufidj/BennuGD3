/*
 * libmod_vec2: user module for bgd3i (loaded dynamically, file libmod3_vec2). Wraps the functions of vec2.c with the module
 * ABI (`INSTANCE * my, int64_t * params`). `bgd3c -t c` uses libmod_vec2.bgdn instead, which calls vec2.c directly.
 */
#include <stdint.h>

#include "bgddl.h"
#include "dlvaracc.h"
#include "xstrings.h"
#include "vec2.h"

BGD_ABI_EXPORT_COMPATIBLE

/* Module variables (declared in libmod_vec2_exports.h); the interpreter finds them by name */
enum { VEC2_INFO_CALLS = 0 };      /* global: vec2_info.calls */
enum { VEC2_HITS = 0 };            /* local: vec2_hits (one per process) */

DLVARFIXUP __bgdexport( libmod_vec2, globals_fixup )[] = { { "vec2_info.calls", NULL, -1, -1 }, { NULL, NULL, -1, -1 } };
DLVARFIXUP __bgdexport( libmod_vec2, locals_fixup )[]  = { { "vec2_hits"      , NULL, -1, -1 }, { NULL, NULL, -1, -1 } };

#define D( i )      ( *( double * ) &params[i] )
#define RET_D( v )  do { double _r = ( v ); return *( int64_t * ) &_r; } while ( 0 )

static int64_t libmod_vec2_dot( INSTANCE * my, int64_t * params )    { RET_D( vec2_dot( D( 0 ), D( 1 ), D( 2 ), D( 3 ) ) ); }
static int64_t libmod_vec2_length( INSTANCE * my, int64_t * params ) { RET_D( vec2_length( D( 0 ), D( 1 ) ) ); }
static int64_t libmod_vec2_hash( INSTANCE * my, int64_t * params ) {
    const char * s = ( const char * ) string_get( params[0] );
    int64_t r = vec2_hash( s ? s : "" );
    string_discard( params[0] );
    return r;
}
static int64_t libmod_vec2_name( INSTANCE * my, int64_t * params )   { return string_new( ( const unsigned char * ) vec2_name() ); }
/* adds one to the local counter of the calling process and to the global one; returns the local one */
static int64_t libmod_vec2_hit( INSTANCE * my, int64_t * params ) {
    GLOINT64( libmod_vec2, VEC2_INFO_CALLS )++;
    return LOCINT64( libmod_vec2, my, VEC2_HITS ) += 1;
}
static int64_t libmod_vec2_calls( INSTANCE * my, int64_t * params )  { return vec2_calls(); }

#include "libmod_vec2_exports.h"

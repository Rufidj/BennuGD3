/*
 * Floating point values in memory that may not be aligned: a FLOAT or DOUBLE after a BYTE in a STRUCT, or behind a pointer of the
 * program. The Cell PPU (PS3) stops the thread at a floating point load or store whose address is not a multiple of 4, but reads
 * integers anywhere. So the bits go through an integer and an aligned temporary; without the empty asm the compiler merges both steps
 * back into the floating point instruction. Elsewhere this compiles to the plain load or store.
 */
#ifndef BGDCORE_UNALIGNED_H
#define BGDCORE_UNALIGNED_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined( __lv2ppu__ )
#  define BGC_INT_ONLY( v ) __asm__( "" : "+r"( v ) )
#else
#  define BGC_INT_ONLY( v ) ( (void) 0 )
#endif

static inline double bgc_ld_double( const void * p ) { uint64_t b; double d; memcpy( &b, p, 8 ); BGC_INT_ONLY( b ); memcpy( &d, &b, 8 ); return d; }
static inline float  bgc_ld_float( const void * p )  { uint32_t b; float f; memcpy( &b, p, 4 ); BGC_INT_ONLY( b ); memcpy( &f, &b, 4 ); return f; }
static inline void   bgc_st_double( void * p, double d ) { uint64_t b; memcpy( &b, &d, 8 ); BGC_INT_ONLY( b ); memcpy( p, &b, 8 ); }
static inline void   bgc_st_float( void * p, float f )   { uint32_t b; memcpy( &b, &f, 4 ); BGC_INT_ONLY( b ); memcpy( p, &b, 4 ); }

/* An array of `n` floats for code that reads it directly: `v` itself, or on PS3 an aligned copy when it needs one, left in `*copy`
 * for the caller to free (NULL otherwise). NULL without memory. */
static inline float * bgc_float_array( float * v, int64_t n, float ** copy ) {
    *copy = NULL;
#if defined( __lv2ppu__ )
    if ( ( (uintptr_t) v & 3 ) && n > 0 ) {
        *copy = (float *) malloc( (size_t) n * sizeof( float ) );
        if ( *copy ) memcpy( *copy, v, (size_t) n * sizeof( float ) );
        return *copy;
    }
#else
    (void) n;
#endif
    return v;
}

#endif

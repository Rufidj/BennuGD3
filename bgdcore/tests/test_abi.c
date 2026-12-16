/* Politicas de ABI de modulos (bgdapps/include/bgddl.h: bgd_abi_check). */
#include <stdio.h>
#include "bgddl.h"

static int fails = 0;
#define CASE(p, a, b, ok) do { bgd_abi_info m = { p, a, b }; int got = bgd_abi_check( &m ) == NULL; \
    if ( got != ( ok ) ) { printf( "FALLA linea %d\n", __LINE__ ); fails++; } } while ( 0 )

int main( void ) {
    CASE( BGD_ABI_EXACT, BGD_INTERNAL_ABI, 0, 1 );
    CASE( BGD_ABI_EXACT, BGD_INTERNAL_ABI + 1, 0, 0 );
    CASE( BGD_ABI_EXACT, BGD_INTERNAL_ABI - 1, 0, 0 );
    CASE( BGD_ABI_COMPATIBLE, BGD_API_MAJOR, BGD_API_MINOR, 1 );
    CASE( BGD_ABI_COMPATIBLE, BGD_API_MAJOR, 0, 1 );                 /* modulo mas viejo (menor menor): carga */
    CASE( BGD_ABI_COMPATIBLE, BGD_API_MAJOR, BGD_API_MINOR + 1, 0 ); /* modulo mas nuevo que el interprete: no */
    CASE( BGD_ABI_COMPATIBLE, BGD_API_MAJOR + 1, 0, 0 );
    CASE( BGD_ABI_COMPATIBLE, BGD_API_MAJOR - 1, 0, 0 );
    CASE( 99, 1, 0, 0 );
    if ( bgd_abi_check( NULL ) == NULL ) { printf( "FALLA: NULL debe rechazarse\n" ); fails++; }
    printf( fails ? "ABI: %d fallos\n" : "ABI OK\n", fails );
    return fails != 0;
}

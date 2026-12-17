/*
 * libmod_netx - lo que libmod_net de BennuGD2 tiene y el de BennuGD3 no: UDP con destino por mensaje (traspaso de NAT),
 * STUN, la IP local y el chat de voz (Opus). Modulo aparte: el libmod_net de BennuGD3 no se toca (import "libmod_netx").
 */
#include <stdlib.h>
#include <string.h>
#include "bgd2x.h"
#include "netx.h"

BGD_ABI_EXPORT_COMPATIBLE

static int64_t libmod_netx_udp_open( INSTANCE *my, int64_t *params ) {
    return ( int64_t )( intptr_t ) net_udp_open( ( int ) params[ 0 ] );
}

static int64_t libmod_netx_udp_sendto( INSTANCE *my, int64_t *params ) {
    const char * ip = string_get( params[ 1 ] );
    int r = net_udp_sendto( ( void * )( intptr_t ) params[ 0 ], ip, ( int ) params[ 2 ], ( const void * )( intptr_t ) params[ 3 ], ( size_t ) params[ 4 ] );
    string_discard( params[ 1 ] );
    return ( int64_t ) r;
}

static int64_t libmod_netx_udp_recv( INSTANCE *my, int64_t *params ) {
    return ( int64_t ) net_udp_recv( ( void * )( intptr_t ) params[ 0 ], ( void * )( intptr_t ) params[ 1 ], ( size_t ) params[ 2 ] );
}

static int64_t libmod_netx_udp_from_ip( INSTANCE *my, int64_t *params ) {
    int64_t r = string_new( net_udp_from_ip( ( void * )( intptr_t ) params[ 0 ] ) );
    string_use( r );
    return r;
}

static int64_t libmod_netx_udp_from_port( INSTANCE *my, int64_t *params ) {
    return ( int64_t ) net_udp_from_port( ( void * )( intptr_t ) params[ 0 ] );
}

static int64_t libmod_netx_udp_close( INSTANCE *my, int64_t *params ) {
    net_udp_close( ( void * )( intptr_t ) params[ 0 ] );
    return 0;
}

static int64_t libmod_netx_udp_stun( INSTANCE *my, int64_t *params ) {
    const char * srv = string_get( params[ 1 ] );
    char * r = net_udp_stun( ( void * )( intptr_t ) params[ 0 ], srv, ( int ) params[ 2 ] );
    string_discard( params[ 1 ] );
    int64_t s = string_new( r ? r : "" );
    if ( r ) free( r );
    string_use( s );
    return s;
}

/* --------------------------------------------------------------------------- */

static int64_t libmod_netx_getlocaladdr( INSTANCE *my, int64_t *params ) {
    int64_t r = 0;
    char * ip = net_getlocaladdr();
    if ( ip ) { r = string_new( ip ) ; free( ip ); } else { r = string_new( "" ) ; }
    string_use( r ) ;
    return r ;
}


/* chat de voz (Opus): sin HAVE_OPUS_VOICE las funciones existen y no hacen nada */
#include "voice.inc"

#ifndef BGDN_NATIVE
#include "libmod_netx_exports.h"
#endif

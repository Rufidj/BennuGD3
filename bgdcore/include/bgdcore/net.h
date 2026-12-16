/*
 *  Red (libmod_net de BGD2): sockets TCP/UDP no bloqueantes con espera por select(). No necesita SDL.
 *  PS3: todavia no portado (bgc_net_open devuelve NULL).
 */
#ifndef BGC_NET_H
#define BGC_NET_H

#include <stddef.h>
#include <bgdcore/export.h>
#include <bgdcore/list.h>

BGC_BEGIN_DECLS

enum bgc_net_mode  { BGC_NET_MODE_SERVER, BGC_NET_MODE_CLIENT };
enum bgc_net_proto { BGC_NET_PROTO_UDP, BGC_NET_PROTO_TCP };

typedef struct bgc_net bgc_net;

BGC_API int  bgc_net_init( void );                  /* 0 / -1 (Winsock, Switch) */
BGC_API void bgc_net_exit( void );

/* addr NULL = cualquiera (servidor) o local (cliente). NULL si falla. */
BGC_API bgc_net * bgc_net_open( int mode, int proto, const char * addr, int port );
BGC_API void      bgc_net_close( bgc_net * n );

/* Espera actividad en los bgc_net de `socks` (timeout en ms, -1 = sin limite). Los que la tienen se anaden a `events` (que se
 * vacia antes; puede ser NULL). Un servidor TCP anade el CLIENTE aceptado, que el llamador debe cerrar. Devuelve el numero de
 * conexiones con eventos, 0 si vence el plazo, -1 si hay error. */
BGC_API int bgc_net_wait( bgc_list * socks, int timeout, bgc_list * events );

/* Bytes sent/received, or -1. Sending to a peer that already closed returns -1. */
BGC_API int bgc_net_send( bgc_net * n, const void * buf, size_t len );
BGC_API int bgc_net_recv( bgc_net * n, void * buf, size_t len );

BGC_API int bgc_net_available_bytes( bgc_net * n );
BGC_API int bgc_net_receive_buffer_size( bgc_net * n );
BGC_API int bgc_net_remote_addr( bgc_net * n, char * buf, size_t size );   /* 0 / -1 */
BGC_API int bgc_net_is_new_connection( const bgc_net * n );
BGC_API int bgc_net_is_message_incoming( const bgc_net * n );

/* resultados de la red en BGD */
#define BGC_NET_ERROR         (-1)
#define BGC_NET_TIMEOUT       0
#define BGC_NET_DISCONNECTED  0

BGC_END_DECLS

#endif

#ifndef NETX_H
#define NETX_H
#include <stddef.h>
char *       net_getlocaladdr( void );
void *       net_udp_open( int port );
int          net_udp_sendto( void * up, const char * ip, int port, const void * buf, size_t len );
int          net_udp_recv( void * up, void * buf, size_t len );
const char * net_udp_from_ip( void * up );
int          net_udp_from_port( void * up );
void         net_udp_close( void * up );
char *       net_udp_stun( void * up, const char * server, int port );
#endif

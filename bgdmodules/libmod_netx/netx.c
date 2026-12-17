/*
 * netx.c - UDP sin conexion, STUN y direccion local (traido de libmod_net de BennuGD2). Solo sockets del sistema: no usa
 * nada de BennuGD3. PS3 no tiene esta parte.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#else
#include <unistd.h>
#include <fcntl.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
typedef int SOCKET;
#define closesocket close
#endif
#include "netx.h"

#ifdef _WIN32
/* Winsock se arranca una vez (BennuGD3 lo hace en su libmod_net, pero este modulo puede ir solo) */
static void netx_wsa( void ) { static int ok = 0; if ( !ok ) { WSADATA w; WSAStartup( MAKEWORD( 2, 2 ), &w ); ok = 1; } }
#else
#define netx_wsa()
#endif

/* IP local (IPv4) por la que se sale a internet: se "conecta" un socket UDP a una direccion publica (no se envia nada) y se lee
   a que direccion local lo asocia el sistema. Devuelve NULL si no hay red. Hay que liberar el resultado con free(). */
char * net_getlocaladdr(void) {
#ifndef PS3_PPU
    netx_wsa();
    struct sockaddr_in dst, loc; socklen_t ll = sizeof(loc);
    SOCKET so = socket(AF_INET, SOCK_DGRAM, 0);
    if (so == (SOCKET)-1) return NULL;
    memset(&dst, 0, sizeof(dst)); dst.sin_family = AF_INET; dst.sin_port = htons(9); inet_pton(AF_INET, "192.0.2.1", &dst.sin_addr);
    if (connect(so, (struct sockaddr *)&dst, sizeof(dst)) != 0 || getsockname(so, (struct sockaddr *)&loc, &ll) != 0) { closesocket(so); return NULL; }
    closesocket(so);
    char *ip = malloc(INET_ADDRSTRLEN);
    if (!ip) return NULL;
    if (!inet_ntop(AF_INET, &loc.sin_addr, ip, INET_ADDRSTRLEN)) { free(ip); return NULL; }
    return ip;
#else
    return NULL;
#endif
}

/* ===========================================================================
 *  UDP con destino por mensaje (para el online del juego: traspaso de NAT, "hole punching").
 *  - net_udp_open: un socket UDP sin conexion, no bloqueante (port 0 = el sistema elige uno).
 *  - net_udp_sendto / net_udp_recv: se envia a (ip, puerto) y se recibe de cualquiera, apuntando quien lo mando.
 *  - net_udp_stun: pregunta a un servidor STUN publico (por el MISMO socket) que direccion publica ve: "ip:puerto".
 * ===========================================================================
 */
#ifndef PS3_PPU
typedef struct { SOCKET sock; struct sockaddr_in from; char fromip[48]; } _udp;

void *net_udp_open(int port) {
    netx_wsa();
    _udp *u = (_udp *)calloc(1, sizeof(_udp));
    if (!u) return NULL;
    u->sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (u->sock == (SOCKET)-1) { free(u); return NULL; }
    struct sockaddr_in a; memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_ANY); a.sin_port = htons((unsigned short)port);
    if (bind(u->sock, (struct sockaddr *)&a, sizeof(a)) != 0) { closesocket(u->sock); free(u); return NULL; }
#ifdef _WIN32
    { u_long nb = 1; ioctlsocket(u->sock, FIONBIO, &nb); }
    { BOOL nr = FALSE; DWORD br = 0; WSAIoctl(u->sock, _WSAIOW(IOC_VENDOR, 12), &nr, sizeof(nr), NULL, 0, &br, NULL, NULL); }   /* SIO_UDP_CONNRESET: un destino caido no rompe el socket */
#elif defined(__PROSPERO__)
    setsockopt(u->sock, SOL_SOCKET, 0x1200, &(int){1}, sizeof(int));     /* la consola rechaza fcntl/FIONBIO: su opcion de "no bloqueante" */
#else
    { int fl = fcntl(u->sock, F_GETFL, 0); fcntl(u->sock, F_SETFL, fl | O_NONBLOCK); }
#endif
    return u;
}

int net_udp_sendto(void *up, const char *ip, int port, const void *buf, size_t len) {
    _udp *u = (_udp *)up;
    struct sockaddr_in a; memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET; a.sin_port = htons((unsigned short)port);
    if (!u || inet_pton(AF_INET, ip, &a.sin_addr) != 1) return -1;
    return (int)sendto(u->sock, (const char *)buf, (int)len, 0, (struct sockaddr *)&a, sizeof(a));
}

/* devuelve los bytes recibidos, 0 si no hay nada, -1 si error */
int net_udp_recv(void *up, void *buf, size_t len) {
    _udp *u = (_udp *)up;
    socklen_t fl = sizeof(u->from);
    int n = (int)recvfrom(u->sock, (char *)buf, (int)len, 0, (struct sockaddr *)&u->from, &fl);
    if (n < 0) {
#ifdef _WIN32
        int e = WSAGetLastError();
        if (e == WSAEWOULDBLOCK || e == WSAECONNRESET) return 0;
#else
        if (errno == EAGAIN || errno == EWOULDBLOCK || errno == ECONNREFUSED) return 0;
#endif
        return -1;
    }
    inet_ntop(AF_INET, &u->from.sin_addr, u->fromip, sizeof(u->fromip));
    return n;
}

const char *net_udp_from_ip(void *up) { _udp *u = (_udp *)up; return u ? u->fromip : ""; }
int net_udp_from_port(void *up) { _udp *u = (_udp *)up; return u ? (int)ntohs(u->from.sin_port) : 0; }
void net_udp_close(void *up) { _udp *u = (_udp *)up; if (u) { closesocket(u->sock); free(u); } }

/* STUN (RFC 5389) minimo: una peticion "Binding" y se lee XOR-MAPPED-ADDRESS. Espera hasta ~1.5 s por servidor. */
char *net_udp_stun(void *up, const char *server, int port) {
    _udp *u = (_udp *)up;
    if (!u) return NULL;
    struct addrinfo hints, *res = NULL; char ps[8];
    memset(&hints, 0, sizeof(hints)); hints.ai_family = AF_INET; hints.ai_socktype = SOCK_DGRAM;
    snprintf(ps, sizeof(ps), "%d", port);
    if (getaddrinfo(server, ps, &hints, &res) != 0 || !res) return NULL;
    unsigned char req[20]; memset(req, 0, sizeof(req));
    req[0] = 0x00; req[1] = 0x01; req[4] = 0x21; req[5] = 0x12; req[6] = 0xA4; req[7] = 0x42;
    for (int i = 8; i < 20; i++) req[i] = (unsigned char)(rand() & 0xFF);
    char *out = NULL;
    for (int intento = 0; intento < 3 && !out; intento++) {
        sendto(u->sock, (const char *)req, 20, 0, res->ai_addr, (socklen_t)res->ai_addrlen);
        for (int w = 0; w < 25 && !out; w++) {                      /* 25 x 20 ms = 0.5 s por intento */
            unsigned char d[512]; struct sockaddr_in from; socklen_t fl = sizeof(from);
            int n = (int)recvfrom(u->sock, (char *)d, sizeof(d), 0, (struct sockaddr *)&from, &fl);
            if (n < 20) {
#ifdef _WIN32
                Sleep(20);
#else
                usleep(20000);
#endif
                continue;
            }
            if (d[0] != 0x01 || d[1] != 0x01 || memcmp(d + 8, req + 8, 12) != 0) continue;       /* no es la respuesta a lo nuestro */
            int i = 20;
            while (i + 4 <= n) {
                int t = (d[i] << 8) | d[i + 1], l = (d[i + 2] << 8) | d[i + 3];
                if (t == 0x0020 && l >= 8 && d[i + 5] == 0x01) {                          /* XOR-MAPPED-ADDRESS, IPv4 */
                    int p = (((d[i + 6] << 8) | d[i + 7]) ^ 0x2112) & 0xFFFF;
                    unsigned char b[4] = { d[i + 8] ^ 0x21, d[i + 9] ^ 0x12, d[i + 10] ^ 0xA4, d[i + 11] ^ 0x42 };
                    out = (char *)malloc(32);
                    if (out) snprintf(out, 32, "%d.%d.%d.%d:%d", b[0], b[1], b[2], b[3], p);
                    break;
                }
                i += 4 + ((l + 3) & ~3);
            }
        }
    }
    freeaddrinfo(res);
    return out;
}
#endif

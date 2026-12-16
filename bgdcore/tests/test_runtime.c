/*
 * libbgdcore - utilidades de ejecucion portadas de libmod_misc y libmod_net: timers (necesitan SDL), FTIME y red (loopback).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <SDL.h>
#include <bgdcore/bgdcore.h>

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- timers ---- */
static int step; static int64_t seen[8];
static int exec_t(bgc_instance *o) {
    switch (step) {                              /* los timers avanzan al completarse cada frame, despues de estos exec */
        case 0: SDL_Delay(60); break;
        case 1: seen[0] = bgc_timers[0]; SDL_Delay(50); break;
        case 2: seen[1] = bgc_timers[0]; bgc_timers[1] = 5000; break;
        case 3: seen[2] = bgc_timers[1]; SDL_Delay(50); break;
        case 4: seen[6] = bgc_timers[1]; bgc_timers_hold = 1; break;
        case 5: seen[3] = bgc_timers[0]; SDL_Delay(100); break;
        case 6: seen[4] = bgc_timers[0]; bgc_timers_hold = 0; SDL_Delay(20); break;
        case 7: seen[5] = bgc_timers[0]; bgc_quit(0); break;
    }
    step++;
    o->h->frame_percent += 100;
    return 0;
}

static void test_timers(void) {
    bgc_config cfg; memset(&cfg, 0, sizeof cfg); cfg.struct_size = sizeof cfg; cfg.flags = BGC_INIT_PLATFORM;
    CHECK(bgc_init(&cfg) == 0, "init: %s", bgc_last_error());
    bgc_instance_desc d; memset(&d, 0, sizeof d); d.type = 1; d.exec = exec_t;
    bgc_instance_create(&d);
    bgc_run();
    CHECK(seen[1] - seen[0] >= 4 && seen[1] - seen[0] < 40, "timer avanza en centesimas: %lld -> %lld", (long long)seen[0], (long long)seen[1]);
    CHECK(seen[2] == 5000 && seen[6] >= 5004 && seen[6] < 5040, "escribir un timer fija su valor y sigue: %lld -> %lld", (long long)seen[2], (long long)seen[6]);
    CHECK(seen[4] == seen[3], "congelado con hold: %lld -> %lld", (long long)seen[3], (long long)seen[4]);
    CHECK(seen[5] - seen[4] < 8, "al soltar no salta el tiempo congelado: %lld -> %lld", (long long)seen[4], (long long)seen[5]);
    bgc_shutdown();
}

/* ---- FTIME ---- */
static void test_ftime(void) {
    char a[128], b[128];
    time_t t = 1700000000;
    static const char *F[] = { "%Y-%m-%d %H:%M:%S", "%e/%k/%l", "%C %u %P %%", "sin formato", "%a %b %j" };
    for (int i = 0; i < 5; i++) {
        size_t n = bgc_format_time(a, sizeof a, F[i], t);
#ifndef _WIN32
        strftime(b, sizeof b, F[i], localtime(&t));
        CHECK(!strcmp(a, b) && n == strlen(b), "ftime '%s': '%s' != '%s'", F[i], a, b);
#else
        CHECK(n == strlen(a), "ftime '%s': longitud", F[i]);
        printf("     ftime '%s' -> '%s'\n", F[i], a);
#endif
    }
    memset(a, 'x', sizeof a);
    CHECK(bgc_format_time(a, 4, "%Y-%m-%d", t) == 0 && a[0] == 0, "no cabe: cadena vacia");
    CHECK(bgc_format_time(a, sizeof a, "", t) == 0 && a[0] == 0, "formato vacio");
}

/* ---- red (loopback) ---- */
static bgc_net *wait_one(bgc_list *socks, bgc_list *ev) {
    void *ctx = NULL;
    if (bgc_net_wait(socks, 2000, ev) <= 0) return NULL;
    return (bgc_net *)bgc_list_walk(ev, &ctx);
}

static void test_net(void) {
    CHECK(bgc_net_init() == 0, "net init");
    bgc_list *socks = bgc_list_create(0), *ev = bgc_list_create(0);
    int port = 46000 + (int)(time(NULL) % 900);
    bgc_net *srv = bgc_net_open(BGC_NET_MODE_SERVER, BGC_NET_PROTO_TCP, "127.0.0.1", port);
    bgc_net *cli = bgc_net_open(BGC_NET_MODE_CLIENT, BGC_NET_PROTO_TCP, "127.0.0.1", port);
    CHECK(srv && cli, "abrir TCP en %d", port);
    if (srv && cli) {
        bgc_list_insertItem(socks, srv);
        bgc_net *peer = wait_one(socks, ev);
        CHECK(peer && bgc_net_is_new_connection(peer) && !bgc_net_is_message_incoming(peer), "conexion nueva");
        if (peer) {
            char buf[64] = { 0 }, ip[64];
            bgc_list_empty(socks, NULL);
            bgc_list_insertItem(socks, peer);
            CHECK(bgc_net_send(cli, "hola", 5) == 5, "enviar");
            bgc_net *m = wait_one(socks, ev);
            CHECK(m == peer && bgc_net_is_message_incoming(peer), "mensaje entrante");
            CHECK(bgc_net_available_bytes(peer) == 5, "bytes disponibles %d", bgc_net_available_bytes(peer));
            CHECK(bgc_net_recv(peer, buf, sizeof buf) == 5 && !strcmp(buf, "hola"), "recibir");
            CHECK(bgc_net_remote_addr(peer, ip, sizeof ip) == 0 && !strcmp(ip, "127.0.0.1"), "ip remota");
            CHECK(bgc_net_receive_buffer_size(peer) > 0, "buffer de recepcion");
            CHECK(bgc_net_wait(socks, 10, NULL) == 0, "sin eventos (events NULL)");
            bgc_net_close(cli); cli = NULL;
            int r = 0;                                  /* BGD2 moria aqui con SIGPIPE */
            for (int i = 0; i < 5 && r >= 0; i++) { SDL_Delay(30); r = bgc_net_send(peer, "x", 1); }
            CHECK(r == -1, "enviar a un extremo cerrado devuelve -1 (r=%d)", r);
            bgc_net_close(peer);
        }
    }
    bgc_net *us = bgc_net_open(BGC_NET_MODE_SERVER, BGC_NET_PROTO_UDP, "127.0.0.1", port + 1);
    bgc_net *uc = bgc_net_open(BGC_NET_MODE_CLIENT, BGC_NET_PROTO_UDP, "127.0.0.1", port + 1);
    CHECK(us && uc, "abrir UDP");
    if (us && uc) {
        char buf[16] = { 0 };
        bgc_list_empty(socks, NULL); bgc_list_insertItem(socks, us);
        CHECK(bgc_net_send(uc, "ping", 5) == 5, "udp enviar");
        CHECK(wait_one(socks, ev) == us && bgc_net_recv(us, buf, sizeof buf) == 5 && !strcmp(buf, "ping"), "udp recibir");
        bgc_list_empty(socks, NULL); bgc_list_insertItem(socks, uc);
        CHECK(bgc_net_send(us, "pong", 5) == 5, "udp responder al remitente");
        CHECK(wait_one(socks, ev) == uc && bgc_net_recv(uc, buf, sizeof buf) == 5 && !strcmp(buf, "pong"), "udp respuesta");
    }
    bgc_net_close(srv); bgc_net_close(cli); bgc_net_close(us); bgc_net_close(uc);
    CHECK(bgc_net_open(BGC_NET_MODE_CLIENT, BGC_NET_PROTO_TCP, "127.0.0.1", 1) == NULL, "puerto cerrado");
    CHECK(bgc_net_send(NULL, "x", 1) == -1 && bgc_net_recv(NULL, NULL, 0) == -1, "NULL");
    bgc_list_free(socks, NULL); bgc_list_free(ev, NULL);
    bgc_net_exit();
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    setvbuf(stdout, NULL, _IONBF, 0);
    test_ftime();
    test_net();
    test_timers();
    printf(fails ? "%d FALLOS\n" : "ok: timers, ftime y red (%d fallos)\n", fails);
    return fails != 0;
}

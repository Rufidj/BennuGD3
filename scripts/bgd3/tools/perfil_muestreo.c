/* muestreador: SIGPROF cada ms de CPU del proceso; al salir vuelca las direcciones y el mapa de memoria */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <ucontext.h>
#define MAXS 400000
static unsigned long pcs[MAXS]; static volatile int n;
static void h(int s, siginfo_t *si, void *uc) { int i = __sync_fetch_and_add(&n, 1); if (i < MAXS) pcs[i] = ((ucontext_t *)uc)->uc_mcontext.gregs[REG_RIP]; }
static void dump(void) {
    struct itimerval off = {0}; setitimer(ITIMER_PROF, &off, 0);
    const char *o = getenv("PROF_OUT"); if (!o) return;
    FILE *f = fopen(o, "w"), *m = fopen("/proc/self/maps", "r"); char l[600];
    while (m && fgets(l, sizeof l, m)) fputs(l, f);
    fputs("---\n", f);
    for (int i = 0; i < n && i < MAXS; i++) fprintf(f, "%lx\n", pcs[i]);
    fclose(f);
}
__attribute__((constructor)) static void ini(void) {
    struct sigaction sa = {0}; sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO | SA_RESTART; sigaction(SIGPROF, &sa, 0);
    struct itimerval it = { { 0, 1000 }, { 0, 1000 } }; setitimer(ITIMER_PROF, &it, 0); atexit(dump);
}

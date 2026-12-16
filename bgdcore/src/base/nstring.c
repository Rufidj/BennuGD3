/* Cadenas con contador de referencias del codigo nativo: ver bgdcore/nstring.h */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <bgdcore/nstring.h>

static const char *pool_lo, *pool_hi;   /* bloque con todos los literales del programa: inmortales por rango, sin cabecera */
static int64_t live;

static void fatal(void) { fprintf(stderr, "ERROR: Runtime error - out of memory\n"); exit(0); }

static int in_pool(const void *p) { return (const char *)p >= pool_lo && (const char *)p < pool_hi; }

/* Cabecera de una cadena asignada aqui; NULL si el valor no lo es (NULL, entero pequeno, desalineado, literal o sin la marca). */
static bgc_nstr_hdr *hdr_of(const void *p) {
    uintptr_t a = (uintptr_t)p;
    bgc_nstr_hdr *h;
    if (a < 4096 || (a & 3) || in_pool(p)) return NULL;
    h = (bgc_nstr_hdr *)((char *)p - sizeof *h);
    return h->magic == BGC_NSTR_MAGIC ? h : NULL;
}

char *bgc_nstr_alloc(size_t len) {
    bgc_nstr_hdr *h = (bgc_nstr_hdr *)malloc(sizeof *h + len + 1);
    char *p;
    if (!h) fatal();
    h->rc = 0; h->magic = BGC_NSTR_MAGIC;
    p = (char *)(h + 1); p[0] = 0; p[len] = 0;
    live++;
    return p;
}

char *bgc_nstr_dupn(const char *s, size_t n) {
    char *p = bgc_nstr_alloc(n);
    if (n) memcpy(p, s, n);
    p[n] = 0;
    return p;
}
char *bgc_nstr_dup(const char *s) { if (!s) s = ""; return bgc_nstr_dupn(s, strlen(s)); }

char *bgc_nstr_cat(const char *a, const char *b) {
    size_t la, lb; char *p;
    if (!a) a = "";
    if (!b) b = "";
    la = strlen(a); lb = strlen(b);
    p = bgc_nstr_alloc(la + lb);
    memcpy(p, a, la); memcpy(p + la, b, lb); p[la + lb] = 0;
    return p;
}

char *bgc_nstr_adopt(char *m) {
    char *p;
    if (!m) return NULL;
    p = bgc_nstr_dup(m);
    free(m);
    return p;
}

void bgc_nstr_use(int64_t id) {
    bgc_nstr_hdr *h = hdr_of((const void *)(intptr_t)id);
    if (h && h->rc != BGC_NSTR_IMMORTAL) h->rc++;     /* al llegar a 0xFFFFFFFF queda inmortal */
}

void bgc_nstr_discard(int64_t id) {
    bgc_nstr_hdr *h = hdr_of((const void *)(intptr_t)id);
    if (!h || h->rc == BGC_NSTR_IMMORTAL || h->rc == 0) return;
    if (--h->rc == 0) { h->magic = 0; live--; free(h); }
}

void bgc_nstr_pool(const char *start, size_t size) { pool_lo = start; pool_hi = start + size; }

int bgc_nstr_valid(const void *p) { return in_pool(p) || hdr_of(p) != NULL; }
uint32_t bgc_nstr_refs(const void *p) { bgc_nstr_hdr *h; if (in_pool(p)) return BGC_NSTR_IMMORTAL; h = hdr_of(p); return h ? h->rc : 0; }
int64_t bgc_nstr_live(void) { return live; }

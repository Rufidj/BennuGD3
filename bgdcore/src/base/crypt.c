/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Licencia zlib (ver bgdcore/crypt.h).
 *
 *  DES segun FIPS 46-3, escrito para BennuGD (sin codigo de terceros). Las permutaciones de la norma solo se usan para
 *  construir tablas; cifrar son intercambios de bits (IP/FP) y busquedas en tabla, como en las implementaciones habituales.
 */
#include <stdlib.h>
#include <bgdcore/crypt.h>

/* Las tablas numeran los bits desde 1, empezando por el mas significativo. */
static const uint8_t P[32] = {
    16, 7, 20, 21, 29, 12, 28, 17, 1, 15, 23, 26, 5, 18, 31, 10, 2, 8, 24, 14, 32, 27, 3, 9, 19, 13, 30, 6, 22, 11, 4, 25 };
static const uint8_t PC1[56] = {
    57, 49, 41, 33, 25, 17,  9,  1, 58, 50, 42, 34, 26, 18, 10,  2, 59, 51, 43, 35, 27, 19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,  7, 62, 54, 46, 38, 30, 22, 14,  6, 61, 53, 45, 37, 29, 21, 13,  5, 28, 20, 12,  4 };
static const uint8_t PC2[48] = {
    14, 17, 11, 24,  1,  5,  3, 28, 15,  6, 21, 10, 23, 19, 12,  4, 26,  8, 16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48, 44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32 };
static const uint8_t SHIFTS[16] = { 1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1 };
static const uint8_t S[8][64] = {
    { 14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7,   0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8,
      4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0,   15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13 },
    { 15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10,   3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5,
      0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15,   13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9 },
    { 10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8,   13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1,
      13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7,   1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12 },
    { 7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15,   13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9,
      10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4,   3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14 },
    { 2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9,   14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6,
      4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14,   11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3 },
    { 12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11,   10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8,
      9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6,   4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13 },
    { 4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1,   13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6,
      1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2,   6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12 },
    { 13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7,   1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2,
      7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8,   2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11 } };

struct bgc_crypt {
    int keys;                       /* 1 (DES) o 3 (3DES) */
    uint32_t sub[3][32];            /* por ronda: trozos de subclave de las cajas pares y de las impares */
};

static uint32_t sp[8][64];          /* caja S seguida de la permutacion P */
static uint64_t pc1tab[8][256];     /* PC1 byte a byte de la clave */
static uint64_t pc2tab[7][256];     /* PC2 byte a byte de C|D, ya en la forma de `sub` (pares << 32 | impares) */
static volatile int ready;

/* `in` tiene `bits` bits utiles; devuelve los `n` que indica la tabla, en su orden. Solo para construir las tablas. */
static uint64_t permute(uint64_t in, int bits, const uint8_t *table, int n) {
    uint64_t out = 0;
    for (int i = 0; i < n; i++) out = (out << 1) | ((in >> (bits - table[i])) & 1);
    return out;
}

/* Dos hilos a la vez escriben los mismos valores. */
static void build_tables(void) {
    for (int box = 0; box < 8; box++)
        for (int six = 0; six < 64; six++) {
            int row = ((six >> 4) & 2) | (six & 1), col = (six >> 1) & 15;
            sp[box][six] = (uint32_t)permute((uint64_t)S[box][row * 16 + col] << (28 - 4 * box), 32, P, 32);
        }
    for (int byte = 0; byte < 8; byte++)
        for (int v = 0; v < 256; v++) pc1tab[byte][v] = permute((uint64_t)v << (56 - 8 * byte), 64, PC1, 56);
    for (int byte = 0; byte < 7; byte++)
        for (int v = 0; v < 256; v++) {
            uint64_t k = permute((uint64_t)v << (48 - 8 * byte), 56, PC2, 48), even = 0, odd = 0;
            for (int box = 0; box < 8; box += 2) {
                even |= ((k >> (42 - 6 * box)) & 63) << (24 - 4 * box);
                odd |= ((k >> (36 - 6 * box)) & 63) << (24 - 4 * box);
            }
            pc2tab[byte][v] = (even << 32) | odd;
        }
    ready = 1;
}

static void schedule(uint32_t sub[32], const uint8_t *key) {
    uint64_t k = 0;
    for (int i = 0; i < 8; i++) k |= pc1tab[i][key[i]];
    uint32_t c = (uint32_t)(k >> 28), d = (uint32_t)(k & 0x0fffffff);
    for (int i = 0; i < 16; i++) {
        c = ((c << SHIFTS[i]) | (c >> (28 - SHIFTS[i]))) & 0x0fffffff;
        d = ((d << SHIFTS[i]) | (d >> (28 - SHIFTS[i]))) & 0x0fffffff;
        uint64_t cd = ((uint64_t)c << 28) | d, r = 0;
        for (int b = 0; b < 7; b++) r |= pc2tab[b][(cd >> (48 - 8 * b)) & 255];
        sub[2 * i] = (uint32_t)(r >> 32);
        sub[2 * i + 1] = (uint32_t)r;
    }
}

/* Intercambia los bits de `b` marcados por `m` con los de `a` que estan `n` posiciones mas arriba. */
#define SWAP(a, b, n, m) do { uint32_t t_ = (((a) >> (n)) ^ (b)) & (m); (b) ^= t_; (a) ^= t_ << (n); } while (0)

/* l ^= f(r, k); k son dos palabras. La expansion E sale de dos rotaciones de r. */
#define ROUND(l, r, k) do { \
        uint32_t x_ = (((r) >> 3) | ((r) << 29)) ^ (k)[0], y_ = (((r) << 1) | ((r) >> 31)) ^ (k)[1]; \
        (l) ^= sp[0][(x_ >> 24) & 63] ^ sp[2][(x_ >> 16) & 63] ^ sp[4][(x_ >> 8) & 63] ^ sp[6][x_ & 63] \
             ^ sp[1][(y_ >> 24) & 63] ^ sp[3][(y_ >> 16) & 63] ^ sp[5][(y_ >> 8) & 63] ^ sp[7][y_ & 63]; \
    } while (0)

/* Las 16 rondas de una etapa, sobre las mitades ya permutadas. Al descifrar, las subclaves van al reves. */
static void rounds(const uint32_t sub[32], uint32_t *pl, uint32_t *pr, int encrypt) {
    uint32_t l = *pl, r = *pr;
    const uint32_t *k = encrypt ? sub : sub + 30;
    int step = encrypt ? 2 : -2;
    for (int i = 0; i < 8; i++) {
        ROUND(l, r, k);
        k += step;
        ROUND(r, l, k);
        k += step;
    }
    *pl = r;                        /* la etapa acaba con las mitades cruzadas */
    *pr = l;
}

static uint32_t load(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static void store(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v;
}

static int setup(bgc_crypt *c, int method, const void *key) {
    if (!key || (method != BGC_CRYPT_DES && method != BGC_CRYPT_3DES)) return -1;
    if (!ready) build_tables();
    c->keys = method == BGC_CRYPT_3DES ? 3 : 1;
    for (int i = 0; i < c->keys; i++) schedule(c->sub[i], (const uint8_t *)key + 8 * i);
    return 0;
}

static int run(const bgc_crypt *c, const void *in, void *out, int64_t blocks, int encrypt) {
    const uint8_t *src = (const uint8_t *)in;
    uint8_t *dst = (uint8_t *)out;
    if (!c || !src || !dst || blocks <= 0) return -1;
    for (; blocks--; src += 8, dst += 8) {
        uint32_t l = load(src), r = load(src + 4);
        SWAP(l, r, 4, 0x0f0f0f0fu);     /* permutacion inicial */
        SWAP(l, r, 16, 0x0000ffffu);
        SWAP(r, l, 2, 0x33333333u);
        SWAP(r, l, 8, 0x00ff00ffu);
        SWAP(l, r, 1, 0x55555555u);
        if (c->keys == 1) rounds(c->sub[0], &l, &r, encrypt);
        else {                          /* EDE: k1, k2 al reves, k3; las permutaciones intermedias se anulan */
            rounds(c->sub[encrypt ? 0 : 2], &l, &r, encrypt);
            rounds(c->sub[1], &l, &r, !encrypt);
            rounds(c->sub[encrypt ? 2 : 0], &l, &r, encrypt);
        }
        SWAP(l, r, 1, 0x55555555u);     /* permutacion final: la inversa */
        SWAP(r, l, 8, 0x00ff00ffu);
        SWAP(r, l, 2, 0x33333333u);
        SWAP(l, r, 16, 0x0000ffffu);
        SWAP(l, r, 4, 0x0f0f0f0fu);
        store(dst, l);
        store(dst + 4, r);
    }
    return 0;
}

bgc_crypt *bgc_crypt_create(int method, const void *key) {
    bgc_crypt *c = (bgc_crypt *)calloc(1, sizeof *c);
    if (c && setup(c, method, key)) { free(c); return NULL; }
    return c;
}

void bgc_crypt_destroy(bgc_crypt *c) { free(c); }

int bgc_crypt_encrypt(const bgc_crypt *c, const void *in, void *out, int64_t blocks) { return run(c, in, out, blocks, 1); }
int bgc_crypt_decrypt(const bgc_crypt *c, const void *in, void *out, int64_t blocks) { return run(c, in, out, blocks, 0); }

int bgc_crypt_data(int method, const void *key, const void *in, void *out, int64_t blocks, int encrypt) {
    bgc_crypt c;
    if (setup(&c, method, key)) return -1;
    return run(&c, in, out, blocks, encrypt);
}

/* bgdcore/nstring.h: cadenas con contador de referencias del codigo nativo (mismo contrato que string_use/string_discard del interprete) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/nstring.h>

static int fails;
#define CHECK(c) do { if (!(c)) { if (fails++ < 10) printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define ID(p) ((int64_t)(intptr_t)(p))

static const char pool[] = "hola\0mundo";

int main(void) {
    char *a, *b, *c;
    int64_t base;
    int i;

    /* contador 0 al crear; use +1; discard -1; al llegar a 0 se libera */
    base = bgc_nstr_live();
    a = bgc_nstr_dup("abc");
    CHECK(!strcmp(a, "abc") && bgc_nstr_valid(a) && bgc_nstr_refs(a) == 0 && bgc_nstr_live() == base + 1);
    bgc_nstr_use(ID(a)); bgc_nstr_use(ID(a));
    CHECK(bgc_nstr_refs(a) == 2);
    bgc_nstr_discard(ID(a));
    CHECK(bgc_nstr_refs(a) == 1 && bgc_nstr_live() == base + 1);
    bgc_nstr_discard(ID(a));
    CHECK(bgc_nstr_live() == base);

    /* descartar una cadena de contador 0 no hace nada (igual que el interprete) */
    b = bgc_nstr_cat("ab", "cd");
    CHECK(!strcmp(b, "abcd"));
    bgc_nstr_discard(ID(b));
    CHECK(bgc_nstr_valid(b) && bgc_nstr_live() == base + 1);
    bgc_nstr_use(ID(b)); bgc_nstr_discard(ID(b));
    CHECK(bgc_nstr_live() == base);

    /* NULL = cadena vacia; dupn; adopt */
    c = bgc_nstr_dup(NULL); CHECK(c[0] == 0);
    bgc_nstr_use(ID(c)); bgc_nstr_discard(ID(c));
    c = bgc_nstr_dupn("abcdef", 3); CHECK(!strcmp(c, "abc"));
    bgc_nstr_use(ID(c)); bgc_nstr_discard(ID(c));
    a = (char *)malloc(4); strcpy(a, "xyz");
    b = bgc_nstr_adopt(a); CHECK(!strcmp(b, "xyz") && bgc_nstr_valid(b));
    bgc_nstr_use(ID(b)); bgc_nstr_discard(ID(b));
    CHECK(bgc_nstr_adopt(NULL) == NULL);
    CHECK(bgc_nstr_live() == base);

    /* literales: inmortales por estar en el bloque registrado, sin cabecera */
    bgc_nstr_pool(pool, sizeof pool);
    CHECK(bgc_nstr_valid(pool) && bgc_nstr_valid(pool + 5) && bgc_nstr_refs(pool + 5) == BGC_NSTR_IMMORTAL);
    bgc_nstr_use(ID(pool)); bgc_nstr_discard(ID(pool)); bgc_nstr_discard(ID(pool)); bgc_nstr_discard(ID(pool + 5));
    CHECK(!strcmp(pool, "hola") && !strcmp(pool + 5, "mundo") && !bgc_nstr_valid(pool + sizeof pool));

    /* lo que no es cadena se ignora: NULL, enteros pequenos, desalineados */
    bgc_nstr_use(0); bgc_nstr_discard(0); bgc_nstr_use(7); bgc_nstr_discard(-1); bgc_nstr_use(0x1000 + 1); bgc_nstr_discard(0xFFC);
    CHECK(!bgc_nstr_valid(NULL) && !bgc_nstr_valid((void *)(intptr_t)5));

    /* saturacion: al llegar al maximo la cadena se vuelve inmortal */
    a = bgc_nstr_dup("sat");
    { bgc_nstr_hdr *h = (bgc_nstr_hdr *)a - 1; h->rc = BGC_NSTR_IMMORTAL - 2; }
    bgc_nstr_use(ID(a)); CHECK(bgc_nstr_refs(a) == BGC_NSTR_IMMORTAL - 1);
    bgc_nstr_use(ID(a)); CHECK(bgc_nstr_refs(a) == BGC_NSTR_IMMORTAL);
    bgc_nstr_use(ID(a)); bgc_nstr_discard(ID(a)); bgc_nstr_discard(ID(a));
    CHECK(bgc_nstr_refs(a) == BGC_NSTR_IMMORTAL && !strcmp(a, "sat"));
    { bgc_nstr_hdr *h = (bgc_nstr_hdr *)a - 1; h->rc = 1; bgc_nstr_discard(ID(a)); }      /* para que LeakSanitizer no la cuente */

    /* muchas cadenas, incluidas las grandes (mmap): no quedan vivas */
    base = bgc_nstr_live();
    for (i = 0; i < 20000; i++) {
        size_t n = (i % 97 == 0) ? 300000 : (size_t)(i % 50);
        char *p = bgc_nstr_alloc(n);
        memset(p, 'x', n); p[n] = 0;
        bgc_nstr_use(ID(p)); CHECK(bgc_nstr_valid(p)); bgc_nstr_discard(ID(p));
    }
    CHECK(bgc_nstr_live() == base);

    printf("%s\n", fails ? "FALLOS" : "todo OK");
    return fails != 0;
}

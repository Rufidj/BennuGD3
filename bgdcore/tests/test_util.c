/* bgdcore/util.h; bgc_rand_range se compara con el RAND original de libmod_misc con la misma semilla. */
#include <stdio.h>
#include <stdlib.h>
#include <bgdcore/util.h>

typedef struct INSTANCE INSTANCE;
int64_t libmod_misc_rand_std(INSTANCE *my, int64_t *params);

static int fails;
#define CHECK(c) do { if (!(c)) { if (fails++ < 10) printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

int main(void) {
    static int64_t ref[20000];
    int64_t lim[20000][2];
    for (int i = 0; i < 20000; i++) {
        lim[i][0] = (i % 7 == 0) ? -5000000000LL : (i * 37) % 1000 - 500;
        lim[i][1] = (i % 11 == 0) ? 5000000000LL : (i * 53) % 700;
    }
    srand(99);
    for (int i = 0; i < 20000; i++) ref[i] = libmod_misc_rand_std(NULL, lim[i]);
    bgc_rand_seed(99);
    for (int i = 0; i < 20000; i++) CHECK(bgc_rand_range(lim[i][0], lim[i][1]) == ref[i]);

    {
        uint16_t a[5] = { 1, 1, 1, 1, 1 }; uint32_t b[5] = { 1, 1, 1, 1, 1 };
        bgc_mem_set16(a, 0xabcd, 3); bgc_mem_set32(b, 0xdeadbeefu, 4);
        CHECK(a[0] == 0xabcd && a[2] == 0xabcd && a[3] == 1);
        CHECK(b[0] == 0xdeadbeefu && b[3] == 0xdeadbeefu && b[4] == 1);
    }
#ifdef __linux__
    CHECK(bgc_memory_total() > 1000000 && bgc_memory_free() > 0 && bgc_memory_free() <= bgc_memory_total());
#endif
    printf("%s\n", fails ? "FALLOS" : "todo OK");
    return fails != 0;
}

/*
 * libbgdcore - ejercita las rutas big-endian de file.c en un host little-endian.
 *
 * Se compila file.c con -DBGC_FORCE_BIG_ENDIAN: el codigo "cree" que el host es big-endian e invierte los bytes al
 * escribir/leer. En este host eso equivale a escribir el valor en orden big-endian. No sustituye probar en un host
 * big-endian real (PS3), pero verifica que la logica de intercambio de bytes (escalares y arrays) es correcta y simetrica.
 *
 * Uso: test_file_be <directorio temporal>
 */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/file.h>
#include <bgdcore/endian.h>

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

int main(int argc, char **argv) {
    char path[2048]; snprintf(path, sizeof path, "%s/be.bin", argc > 1 ? argv[1] : ".");
    CHECK(BGC_BYTEORDER == BGC_BIG_ENDIAN, "el test debe compilarse con BGC_FORCE_BIG_ENDIAN");

    int16_t s16 = 0x0102; uint32_t u32 = 0x01020304; int64_t s64 = 0x0102030405060708LL;
    int16_t a16[2] = { 0x0A0B, 0x0C0D }; int32_t a32[2] = { 0x11223344, 0x55667788 };
    bgc_file *fp = bgc_file_open(path, "wb0");
    bgc_file_writeSint16(fp, &s16); bgc_file_writeUint32(fp, &u32); bgc_file_writeSint64(fp, &s64);
    bgc_file_writeSint16A(fp, a16, 2); bgc_file_writeSint32A(fp, a32, 2);
    bgc_file_close(fp);

    unsigned char raw[64]; FILE *f = fopen(path, "rb"); size_t n = fread(raw, 1, sizeof raw, f); fclose(f);
    static const unsigned char exp[] = { 1, 2,  1, 2, 3, 4,  1, 2, 3, 4, 5, 6, 7, 8,  0x0A, 0x0B, 0x0C, 0x0D,
                                         0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88 };
    CHECK(n == sizeof exp && !memcmp(raw, exp, sizeof exp), "orden de bytes escrito (%zu bytes)", n);

    fp = bgc_file_open(path, "rb0");
    int16_t r16 = 0, ra16[2] = {0}; uint32_t r32 = 0; int64_t r64 = 0; int32_t ra32[2] = {0};
    CHECK(bgc_file_readSint16(fp, &r16) == 2 && bgc_file_readUint32(fp, &r32) == 4 && bgc_file_readSint64(fp, &r64) == 8 &&
          bgc_file_readSint16A(fp, ra16, 2) == 2 && bgc_file_readSint32A(fp, ra32, 2) == 2, "lecturas");
    CHECK(r16 == s16 && r32 == u32 && r64 == s64 && !memcmp(ra16, a16, sizeof a16) && !memcmp(ra32, a32, sizeof a32), "ida y vuelta simetrica");
    bgc_file_close(fp);

    /* macros BGC_ARRANGE_* */
    uint32_t w[3] = { 0x01020304, 0x0A0B0C0D, 0 };
    BGC_ARRANGE_DWORDS(w, 2);
    CHECK(w[0] == 0x04030201 && w[1] == 0x0D0C0B0A && w[2] == 0, "BGC_ARRANGE_DWORDS");
    uint16_t h = 0x1234; BGC_ARRANGE_WORD(&h); CHECK(h == 0x3412, "BGC_ARRANGE_WORD");
    uint64_t q = 0x0102030405060708ULL; BGC_ARRANGE_QWORD(&q); CHECK(q == 0x0807060504030201ULL, "BGC_ARRANGE_QWORD");
    remove(path);
    printf(fails ? "\n%d FALLOS\n" : "ok   rutas big-endian de file.c y macros ARRANGE (simuladas)\n", fails);
    return fails != 0;
}

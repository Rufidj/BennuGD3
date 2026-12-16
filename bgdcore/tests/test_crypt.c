/* DES / 3DES con vectores fijos (contrastados con OpenSSL el 2026-12-16). */
#include <stdio.h>
#include <string.h>
#include <bgdcore/crypt.h>

static int fails;
#define CHECK(c) do { if (!(c)) { fails++; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

int main(void) {
    static const unsigned char key[8] = { 0x13, 0x34, 0x57, 0x79, 0x9b, 0xbc, 0xdf, 0xf1 };
    static const unsigned char plain[8] = { 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef };
    static const unsigned char cipher[8] = { 0x85, 0xe8, 0x13, 0x54, 0x0f, 0x0a, 0xb4, 0x05 };
    /* 3DES de 4 bloques segun OpenSSL: con ellos se recorre la mayor parte de las tablas */
    static const unsigned char triple[32] = {
        0xf4, 0xc8, 0xf7, 0x85, 0x84, 0x2c, 0x01, 0x19,
        0x4a, 0x4e, 0xcd, 0xd4, 0x6e, 0xe0, 0x4c, 0xde,
        0x4b, 0xd9, 0x95, 0xb4, 0x1e, 0xfb, 0x76, 0x28,
        0x17, 0x03, 0x02, 0xaa, 0x62, 0xad, 0xea, 0xaa,
    };
    unsigned char key3[24], data[32], copy[32], out[8];
    bgc_crypt *c = bgc_crypt_create(BGC_CRYPT_DES, key);
    CHECK(c != NULL);
    CHECK(bgc_crypt_encrypt(c, plain, out, 1) == 0 && !memcmp(out, cipher, 8));
    CHECK(bgc_crypt_decrypt(c, cipher, out, 1) == 0 && !memcmp(out, plain, 8));
    CHECK(bgc_crypt_encrypt(c, plain, out, 0) == -1 && bgc_crypt_encrypt(c, NULL, out, 1) == -1);
    bgc_crypt_destroy(c);
    CHECK(bgc_crypt_create(99, key) == NULL && bgc_crypt_data(BGC_CRYPT_NONE, key, plain, out, 1, 1) == -1);

    /* 3DES con las tres claves iguales es DES; con tres distintas, ida y vuelta sobre el mismo buffer */
    for (int i = 0; i < 24; i++) key3[i] = key[i % 8];
    CHECK(bgc_crypt_data(BGC_CRYPT_3DES, key3, plain, out, 1, 1) == 0 && !memcmp(out, cipher, 8));
    for (int i = 0; i < 24; i++) key3[i] = (unsigned char)(i * 11 + 3);
    for (int i = 0; i < 32; i++) data[i] = copy[i] = (unsigned char)(i * 7);
    CHECK(bgc_crypt_data(BGC_CRYPT_3DES, key3, data, data, 4, 1) == 0 && !memcmp(data, triple, 32));
    CHECK(bgc_crypt_data(BGC_CRYPT_3DES, key3, data, data, 4, 0) == 0 && !memcmp(data, copy, 32));

    if (!fails) puts("ok   DES y 3DES");
    return fails != 0;
}

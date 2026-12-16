/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *
 *  This file is part of Bennu Game Development
 *
 *  This software is provided 'as-is', without any express or implied
 *  warranty. In no event will the authors be held liable for any damages
 *  arising from the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not
 *     claim that you wrote the original software. If you use this software
 *     in a product, an acknowledgment in the product documentation would be
 *     appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software.
 *
 *     3. This notice may not be removed or altered from any source
 *     distribution.
 *
 */

/* libbgdcore - DES y 3DES en modo ECB (CRYPT_* de BennuGD), sin dependencias externas.
 * DES ya no es seguro frente a un atacante: se mantiene para leer y escribir los datos de juegos que lo usan. */

#ifndef BGDCORE_CRYPT_H
#define BGDCORE_CRYPT_H

#include <stdint.h>
#include <bgdcore/export.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    BGC_CRYPT_NONE = 0,
    BGC_CRYPT_DES,
    BGC_CRYPT_3DES
};

typedef struct bgc_crypt bgc_crypt;

/* key: 8 bytes (DES) o 24 (3DES); el bit de paridad de cada byte se ignora. NULL si el metodo no existe. */
BGC_API bgc_crypt *bgc_crypt_create(int method, const void *key);
BGC_API void bgc_crypt_destroy(bgc_crypt *c);

/* Cifran o descifran `blocks` bloques de 8 bytes de `in` en `out` (pueden ser el mismo). 0, o -1 si algo no vale. */
BGC_API int bgc_crypt_encrypt(const bgc_crypt *c, const void *in, void *out, int64_t blocks);
BGC_API int bgc_crypt_decrypt(const bgc_crypt *c, const void *in, void *out, int64_t blocks);

/* Lo mismo de una vez, sin guardar el objeto. */
BGC_API int bgc_crypt_data(int method, const void *key, const void *in, void *out, int64_t blocks, int encrypt);

#ifdef __cplusplus
}
#endif

#endif

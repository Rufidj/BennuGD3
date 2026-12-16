# crypt

## Funciones

### `bgc_crypt *bgc_crypt_create(int method, const void *key)`

> Cabecera: key: 8 bytes (DES) o 24 (3DES); el bit de paridad de cada byte se ignora. NULL si el metodo no existe.

<!-- contrato:Funciones:bgc_crypt_create -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_crypt_destroy(bgc_crypt *c)`

<!-- contrato:Funciones:bgc_crypt_destroy -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_crypt_encrypt(const bgc_crypt *c, const void *in, void *out, int64_t blocks)`

> Cabecera: Cifran o descifran `blocks` bloques de 8 bytes de `in` en `out` (pueden ser el mismo). 0, o -1 si algo no vale.

<!-- contrato:Funciones:bgc_crypt_encrypt -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_crypt_decrypt(const bgc_crypt *c, const void *in, void *out, int64_t blocks)`

<!-- contrato:Funciones:bgc_crypt_decrypt -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_crypt_data(int method, const void *key, const void *in, void *out, int64_t blocks, int encrypt)`

> Cabecera: Lo mismo de una vez, sin guardar el objeto.

<!-- contrato:Funciones:bgc_crypt_data -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

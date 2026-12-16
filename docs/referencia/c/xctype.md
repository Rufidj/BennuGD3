# xctype

## Funciones

### `void bgc_ctype_init(void)`

> Cabecera: Inicializa las tablas (idempotente).

<!-- contrato:Funciones:bgc_ctype_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `unsigned char bgc_cp850_to_latin1(unsigned char c)`

> Cabecera: CP850 -> ISO-8859-1 de un caracter.

<!-- contrato:Funciones:bgc_cp850_to_latin1 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_utf8_to_iso8859_1(unsigned char *in, int inlen, unsigned char *out, int outlen)`

> Cabecera: UTF-8 -> ISO-8859-1. `out` debe tener outlen+1 bytes (se escribe un NUL final). Devuelve los bytes convertidos.

<!-- contrato:Funciones:bgc_utf8_to_iso8859_1 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

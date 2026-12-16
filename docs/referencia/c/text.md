# text

## Funciones

### `char *bgc_text_substr(const char *s, int first, int len)`

> Cabecera: SUBSTR: `first` negativo cuenta desde el final; `len` negativo = hasta `len`+1 caracteres antes del final. Fuera de rango devuelve "" (nunca NULL salvo falta de memoria).

<!-- contrato:Funciones:bgc_text_substr -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_text_find(const char *s, const char *needle, int first)`

> Cabecera: FIND / RFIND: posicion de `needle` o -1. FIND empieza en `first` (negativo: desde el final); RFIND, `first` contado desde el final (negativo: desde el principio).

<!-- contrato:Funciones:bgc_text_find -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_text_rfind(const char *s, const char *needle, int first)`

<!-- contrato:Funciones:bgc_text_rfind -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_text_upper(const char *s)`

<!-- contrato:Funciones:bgc_text_upper -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_text_lower(const char *s)`

<!-- contrato:Funciones:bgc_text_lower -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_text_strip(const char *s)`

> Cabecera: STRIP: sin espacios, tabuladores ni saltos de linea al principio y al final.

<!-- contrato:Funciones:bgc_text_strip -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_text_format(double number, int dec, char point, char thousands)`

> Cabecera: FORMAT: `dec` decimales (-1 = los de %f), `point` como separador decimal y `thousands` (0 = ninguno) cada tres cifras.

<!-- contrato:Funciones:bgc_text_format -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_text_casecmp(const char *a, const char *b)`

> Cabecera: Compara sin distinguir mayusculas: como strcmp.

<!-- contrato:Funciones:bgc_text_casecmp -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_text_pad(const char *s, int total, int align)`

> Cabecera: PAD: rellena con espacios hasta `total` caracteres; align 0 = a la izquierda del texto (texto a la derecha), 1 = a la derecha.

<!-- contrato:Funciones:bgc_text_pad -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_text_tok(const char *s, const char *delimiters)`

> Cabecera: TOK, como strtok: con `s` != NULL empieza una cadena nueva (la copia); con NULL sigue con la anterior. Devuelve el siguiente trozo o NULL; el puntero vale hasta la siguiente llamada. No es reentrante.

<!-- contrato:Funciones:bgc_text_tok -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

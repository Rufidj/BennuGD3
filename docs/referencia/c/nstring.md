# nstring

## Funciones

### `char *bgc_nstr_alloc(size_t len)`

> Cabecera: Reserva una cadena de `len` caracteres (mas el 0 final, que ya esta puesto; el resto sin inicializar). Contador 0. Si no hay memoria termina el programa.

<!-- contrato:Funciones:bgc_nstr_alloc -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_nstr_dup(const char *s)`

> Cabecera: copia (NULL = "")

<!-- contrato:Funciones:bgc_nstr_dup -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_nstr_dupn(const char *s, size_t n)`

> Cabecera: copia (NULL = "") copia los n primeros caracteres

<!-- contrato:Funciones:bgc_nstr_dupn -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_nstr_cat(const char *a, const char *b)`

> Cabecera: copia los n primeros caracteres a + b (NULL = "")

<!-- contrato:Funciones:bgc_nstr_cat -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_nstr_adopt(char *malloced)`

> Cabecera: Adopta un texto reservado con malloc (lo copia y lo libera): para lo que devuelven las funciones de bgdcore/text.h. NULL -> NULL.

<!-- contrato:Funciones:bgc_nstr_adopt -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_nstr_use(int64_t id)`

<!-- contrato:Funciones:bgc_nstr_use -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_nstr_discard(int64_t id)`

<!-- contrato:Funciones:bgc_nstr_discard -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_nstr_pool(const char *start, size_t size)`

> Cabecera: Registra el bloque contiguo con todos los literales del programa: cualquier puntero dentro de el es inmortal (sin cabecera ni contador).

<!-- contrato:Funciones:bgc_nstr_pool -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_nstr_valid(const void *p)`

> Cabecera: 1 si es un literal del bloque o una cadena asignada aqui

<!-- contrato:Funciones:bgc_nstr_valid -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `uint32_t bgc_nstr_refs(const void *p)`

> Cabecera: 1 si es un literal del bloque o una cadena asignada aqui contador (0 si no es valida)

<!-- contrato:Funciones:bgc_nstr_refs -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_nstr_live(void)`

> Cabecera: contador (0 si no es valida) cadenas reservadas y aun sin liberar

<!-- contrato:Funciones:bgc_nstr_live -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

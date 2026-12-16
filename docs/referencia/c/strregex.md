# strregex

## Funciones

### `int bgc_regex_search(const char *pattern, const char *str, bgc_regex_groups *groups)`

> Cabecera: Posicion de la primera coincidencia (o -1). `groups` puede ser NULL.

<!-- contrato:Funciones:bgc_regex_search -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_regex_replace(const char *pattern, const char *str, const char *rep, bgc_regex_groups *first)`

> Cabecera: Cadena nueva (malloc; liberar con free) con cada coincidencia sustituida por `rep`. NULL solo si no hay memoria. `first` (puede ser NULL) recibe los grupos de la primera coincidencia.

<!-- contrato:Funciones:bgc_regex_replace -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_regex_split(const char *pattern, const char *str, bgc_regex_piece *out, int max)`

> Cabecera: Trocea `str` usando las coincidencias del patron como separador. Rellena hasta `max` trozos y devuelve cuantos.

<!-- contrato:Funciones:bgc_regex_split -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_regex_join(const char *sep, const char *const *items, int64_t count)`

> Cabecera: Une `count` cadenas con `sep`. Cadena nueva (malloc; liberar con free).

<!-- contrato:Funciones:bgc_regex_join -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

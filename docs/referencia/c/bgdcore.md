# bgdcore

## Funciones

### `int bgc_init(const bgc_config *cfg)`

> Cabecera: Inicializa el core. `cfg` puede ser NULL (valores por defecto). Devuelve 0 si va bien, -1 si no (ver bgc_last_error). Llamar dos veces sin bgc_shutdown() entre medias es un error.

<!-- contrato:Funciones:bgc_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_shutdown(void)`

> Cabecera: Destruye los objetos que queden (llamando a on_destroy), borra los hooks y libera todo.

<!-- contrato:Funciones:bgc_shutdown -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_is_initialized(void)`

<!-- contrato:Funciones:bgc_is_initialized -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_version(void)`

<!-- contrato:Funciones:bgc_version -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_last_error(void)`

> Cabecera: Ultimo error (cadena estatica, nunca NULL; "" si no hubo).

<!-- contrato:Funciones:bgc_last_error -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

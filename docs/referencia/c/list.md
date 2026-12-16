# list

## Funciones

### `bgc_list *bgc_list_create(int max_pool_size)`

> Cabecera: max_pool_size: nodos que se conservan para reutilizar; -1 = 1024 por defecto.

<!-- contrato:Funciones:bgc_list_create -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_list_free(bgc_list *list, bgc_free_fn free_fn)`

<!-- contrato:Funciones:bgc_list_free -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_list_empty(bgc_list *list, bgc_free_fn free_fn)`

<!-- contrato:Funciones:bgc_list_empty -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_list_insertItem(bgc_list *list, void *data)`

<!-- contrato:Funciones:bgc_list_insertItem -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_list_removeItem(bgc_list *list, void *data, bgc_free_fn free_fn)`

<!-- contrato:Funciones:bgc_list_removeItem -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void *bgc_list_walk(bgc_list *list, void **context)`

> Cabecera: Recorrido: context debe empezar en NULL; devuelve NULL al terminar.

<!-- contrato:Funciones:bgc_list_walk -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_list_size(bgc_list *list)`

<!-- contrato:Funciones:bgc_list_size -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

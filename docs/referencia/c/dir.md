# dir

## Funciones

### `int bgc_dir_info_fullpath(const bgc_dir_info *info, char *out, size_t size)`

> Cabecera: Ruta completa de la entrada (path + filename) en `out`. Devuelve 0, o -1 si no cabe (out queda truncado y terminado en NUL).

<!-- contrato:Funciones:bgc_dir_info_fullpath -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_dir_path_convert(const char *path)`

> Cabecera: Cambia '\' por '/' (o al reves en Windows). Devuelve una copia (malloc) o NULL.

<!-- contrato:Funciones:bgc_dir_path_convert -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_dir_current(void)`

> Cabecera: Directorio actual (malloc, nunca NULL salvo falta de memoria; cadena vacia si getcwd falla).

<!-- contrato:Funciones:bgc_dir_current -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_dir_change(const char *dir)`

> Cabecera: 0 si va bien, -1 si falla (como chdir/mkdir/rmdir; BGD2 devolvia 0 tambien si faltaba memoria: aqui es -1).

<!-- contrato:Funciones:bgc_dir_change -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_dir_create(const char *dir)`

<!-- contrato:Funciones:bgc_dir_create -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_dir_delete(const char *dir)`

<!-- contrato:Funciones:bgc_dir_delete -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_dir_deletefile(const char *filename)`

> Cabecera: OJO, al reves que las anteriores: 1 si se borro, 0 si fallo.

<!-- contrato:Funciones:bgc_dir_deletefile -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_dir *bgc_dir_open(const char *pattern)`

> Cabecera: Abre un listado. NULL si el patron no encuentra nada o no se puede leer.

<!-- contrato:Funciones:bgc_dir_open -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_dir_close(bgc_dir *dir)`

> Cabecera: acepta NULL

<!-- contrato:Funciones:bgc_dir_close -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_dir_info *bgc_dir_read(bgc_dir *dir)`

> Cabecera: Siguiente entrada, o NULL al terminar. El puntero es valido hasta la siguiente llamada o el cierre. Sin orden definido.

<!-- contrato:Funciones:bgc_dir_read -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_dir_path(const bgc_dir *dir)`

> Cabecera: el patron con que se abrio (NULL si dir es NULL)

<!-- contrato:Funciones:bgc_dir_path -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

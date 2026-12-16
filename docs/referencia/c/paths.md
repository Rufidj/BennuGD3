# paths

## Funciones

### `char *bgc_path_base( void )`

> Cabecera: Carpeta del ejecutable, con barra final (en Switch, "romfs:/").

<!-- contrato:Funciones:bgc_path_base -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_path_pref( const char *organization, const char *application )`

> Cabecera: Carpeta para guardar datos de usuario de `organization`/`application`, con barra final; la crea si no existe.

<!-- contrato:Funciones:bgc_path_pref -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `char *bgc_system_preferred_language( void )`

> Cabecera: Idioma preferido del usuario (codigo corto, p.ej. "es"), o NULL.

<!-- contrato:Funciones:bgc_system_preferred_language -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_app_start( const char *argv0 )`

> Cabecera: Arranque de un programa: deja las rutas relativas apuntando a sus recursos. Switch: monta romfs y entra en "romfs:/". PS3: usa la carpeta de argv0. En el resto no hace nada (vale el directorio de trabajo).

<!-- contrato:Funciones:bgc_app_start -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

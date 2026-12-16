# gfx_shaders

## Funciones

### `int bgc_gfx_shader_get_language(void)`

<!-- contrato:Funciones:bgc_gfx_shader_get_language -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_shader_get_min_version(void)`

<!-- contrato:Funciones:bgc_gfx_shader_get_min_version -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_shader_get_max_version(void)`

<!-- contrato:Funciones:bgc_gfx_shader_get_max_version -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_shader * bgc_gfx_shader_create( char * vertex, char * fragment )`

<!-- contrato:Funciones:bgc_gfx_shader_create -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_shader_free( bgc_shader * shader )`

<!-- contrato:Funciones:bgc_gfx_shader_free -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char * bgc_gfx_shader_get_message( void )`

> Cabecera: ultimo error de compilacion o enlace ("" si el ultimo bgc_gfx_shader_create funciono)

<!-- contrato:Funciones:bgc_gfx_shader_get_message -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_shader_activate( bgc_shader * shader )`

<!-- contrato:Funciones:bgc_gfx_shader_activate -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_shader_deactivate( void )`

<!-- contrato:Funciones:bgc_gfx_shader_deactivate -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int shader_getattributelocation( bgc_shader * shader, const char * name )`

<!-- contrato:Funciones:shader_getattributelocation -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_shader_getuniformlocation( bgc_shader * shader, const char * name )`

<!-- contrato:Funciones:bgc_gfx_shader_getuniformlocation -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_shader_set_param( bgc_shader_parameters * params, int type, int location, int n_values, void *values, int image_unit, int num_matrices, int num_rows, int num_columns, int transpose )`

<!-- contrato:Funciones:bgc_gfx_shader_set_param -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_shader_set_param_image( bgc_shader_parameters * params, int location, int64_t file, int64_t code, int image_unit )`

> Cabecera: parametro de imagen por identificador (file, code): si el grafico se libera, no se usa memoria liberada

<!-- contrato:Funciones:bgc_gfx_shader_set_param_image -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_shader_get_param( bgc_shader_parameters * params, int location, int *type, int *n_values, void **values, int *image_unit, int *num_matrices, int *num_rows, int *num_columns, int *transpose)`

<!-- contrato:Funciones:bgc_gfx_shader_get_param -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_shader_parameters * bgc_gfx_shader_create_parameters( int num_params )`

<!-- contrato:Funciones:bgc_gfx_shader_create_parameters -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_shader_free_parameters( bgc_shader_parameters* params )`

<!-- contrato:Funciones:bgc_gfx_shader_free_parameters -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_shader_apply_parameters( bgc_shader_parameters* params )`

<!-- contrato:Funciones:bgc_gfx_shader_apply_parameters -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

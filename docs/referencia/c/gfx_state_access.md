# gfx_state_access

## Funciones

### `void bgc_gfx_scroll_set_pos(int64_t n, double x0, double y0)`

> Cabecera: ---- scroll[n] (n = 0 .. BGC_MAX_SCROLLS-1); el scroll en si se crea con bgc_gfx_scroll_start ---- scroll[n].x0, y0

<!-- contrato:Funciones:bgc_gfx_scroll_set_pos -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_scroll_get_pos(int64_t n, double *x0, double *y0)`

> Cabecera: scroll[n].x0, y0 -1 si n no es valido

<!-- contrato:Funciones:bgc_gfx_scroll_get_pos -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_scroll_set_camera(int64_t n, int64_t instance_id)`

> Cabecera: -1 si n no es valido proceso que sigue (0 = ninguno)

<!-- contrato:Funciones:bgc_gfx_scroll_set_camera -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_scroll_set_ratio(int64_t n, double ratio)`

> Cabecera: proceso que sigue (0 = ninguno) velocidad relativa del fondo (0 = igual que el primer plano)

<!-- contrato:Funciones:bgc_gfx_scroll_set_ratio -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_scroll_set_speed(int64_t n, double speed)`

> Cabecera: velocidad relativa del fondo (0 = igual que el primer plano) tope de velocidad de la camara (0 = sin tope)

<!-- contrato:Funciones:bgc_gfx_scroll_set_speed -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_scroll_set_z(int64_t n, int64_t z)`

> Cabecera: tope de velocidad de la camara (0 = sin tope)

<!-- contrato:Funciones:bgc_gfx_scroll_set_z -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_scroll_set_follow(int64_t n, int64_t other)`

> Cabecera: este scroll copia la posicion de `other` (-1 = ninguno)

<!-- contrato:Funciones:bgc_gfx_scroll_set_follow -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_scroll_set_camera_regions(int64_t n, int64_t region1, int64_t region2)`

> Cabecera: este scroll copia la posicion de `other` (-1 = ninguno) zonas de la camara (-1 = ninguna)

<!-- contrato:Funciones:bgc_gfx_scroll_set_camera_regions -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_set_default_color(uint8_t r, uint8_t g, uint8_t b)`

> Cabecera: ---- valores por defecto de los textos nuevos (text.*) ----

<!-- contrato:Funciones:bgc_gfx_text_set_default_color -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_set_default_alpha(uint8_t alpha)`

<!-- contrato:Funciones:bgc_gfx_text_set_default_alpha -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_set_default_z(int64_t z)`

<!-- contrato:Funciones:bgc_gfx_text_set_default_z -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_set_default_region(int64_t region)`

> Cabecera: -1 = toda la pantalla

<!-- contrato:Funciones:bgc_gfx_text_set_default_region -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_background_set_graph(int64_t file, int64_t graph)`

> Cabecera: ---- fondo (background.*) ---- graph 0 = sin fondo

<!-- contrato:Funciones:bgc_gfx_background_set_graph -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_background_set_color(uint8_t r, uint8_t g, uint8_t b)`

> Cabecera: graph 0 = sin fondo

<!-- contrato:Funciones:bgc_gfx_background_set_color -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_background_set_flags(int64_t flags)`

<!-- contrato:Funciones:bgc_gfx_background_set_flags -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_wm_exit_requested(void)`

> Cabecera: ---- ventana (wm_info.*) ---- 1 si se cerro la ventana (SDL_QUIT)

<!-- contrato:Funciones:bgc_gfx_wm_exit_requested -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_wm_request_exit(void)`

> Cabecera: 1 si se cerro la ventana (SDL_QUIT) como cerrar la ventana: el programa lo ve en wm_info.exit_status

<!-- contrato:Funciones:bgc_gfx_wm_request_exit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_wm_clear_exit(void)`

> Cabecera: como cerrar la ventana: el programa lo ve en wm_info.exit_status anula una peticion de salida

<!-- contrato:Funciones:bgc_gfx_wm_clear_exit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_wm_is_focused(void)`

> Cabecera: anula una peticion de salida

<!-- contrato:Funciones:bgc_gfx_wm_is_focused -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_wm_is_visible(void)`

> Cabecera: 0 si esta minimizada

<!-- contrato:Funciones:bgc_gfx_wm_is_visible -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

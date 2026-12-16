# gfx_state

## Funciones

### `void bgc_render_init(bgc_render *r)`

> Cabecera: Valores por defecto (los de los locals declarados en el DCB).

<!-- contrato:Funciones:bgc_render_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_instance_attach_render(bgc_instance *o, bgc_render *r)`

> Cabecera: Asocia `r` al objeto y lo registra en la lista de dibujo (por z). Se retira solo al destruir el objeto. 0 / -1.

<!-- contrato:Funciones:bgc_instance_attach_render -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_instance_detach_render(bgc_instance *o)`

<!-- contrato:Funciones:bgc_instance_detach_render -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_collider_init(bgc_collider *c)`

> Cabecera: Componente de colision: lo necesita el objeto que PREGUNTA (bgc_gfx_collision) y el que quiera una caja virtual propia. La memoria es del llamador. El recorrido se reinicia solo antes de cada ejecucion del objeto.

<!-- contrato:Funciones:bgc_collider_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_instance_attach_collider(bgc_instance *o, bgc_collider *c)`

> Cabecera: c NULL = quitar

<!-- contrato:Funciones:bgc_instance_attach_collider -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_gfx_instance_create(const bgc_instance_desc *desc, int64_t file, int64_t graph, double x, double y)`

> Cabecera: Proceso con grafico (en BGD: graph=, x=, y=): crea la instancia de `desc` y le pone render y collider propiedad del motor, que se liberan solos al destruirla. desc->user sigue siendo del llamador. NULL si falla (sin graficos iniciados, o lo mismo que bgc_instance_create). Como bgc_instance_create, no la ejecuta; on_create se llama antes de que exista el render. /

<!-- contrato:Funciones:bgc_gfx_instance_create -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_render *bgc_gfx_instance_render(const bgc_instance *o)`

> Cabecera: Render de una instancia (NULL si o es NULL o no tiene): bgc_gfx_instance_render(bgc_instance_get(id))->x

<!-- contrato:Funciones:bgc_gfx_instance_render -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_fade_screen_on(int ms, int region)`

> Cabecera: FADE_ON / FADE_OFF de BGD: la pantalla aparece / se va a negro en `ms` milisegundos. region 0 = toda la pantalla. bgc_gfx_state.fade_info.fading vale 1 mientras dura.

<!-- contrato:Funciones:bgc_gfx_fade_screen_on -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_fade_screen_off(int ms, int region)`

<!-- contrato:Funciones:bgc_gfx_fade_screen_off -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_state_bind(void *external)`

> Cabecera: Usa `external` (con el layout de arriba, valida mientras se use gfx) como estado; NULL = el propio. No copia ni inicializa: llamar antes de bgc_gfx_init no sirve si se quiere conservar su contenido (init pone los valores por defecto).

<!-- contrato:Funciones:bgc_gfx_state_bind -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_state_reset(void)`

> Cabecera: Pone el estado a los valores por defecto.

<!-- contrato:Funciones:bgc_gfx_state_reset -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_init(void)`

> Cabecera: Los hace bgc_init() con BGC_INIT_GFX. Registran los hooks de frame de BGD2: 9500 espera de frame, 9000 dibujo, 4700 ventana.

<!-- contrato:Funciones:bgc_gfx_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_shutdown(void)`

<!-- contrato:Funciones:bgc_gfx_shutdown -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_is_initialized(void)`

<!-- contrato:Funciones:bgc_gfx_is_initialized -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_set_string_resolver(bgc_gfx_string_fn fn)`

<!-- contrato:Funciones:bgc_gfx_set_string_resolver -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_set_hold_callback(bgc_gfx_hold_fn fn)`

<!-- contrato:Funciones:bgc_gfx_set_hold_callback -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_set_app_title(const char *title)`

> Cabecera: Titulo de la ventana por defecto (BGD2 usaba appname).

<!-- contrato:Funciones:bgc_gfx_set_app_title -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_set_verbose(int on)`

> Cabecera: Mensajes informativos del render (BGD2 los imprimia siempre).

<!-- contrato:Funciones:bgc_gfx_set_verbose -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_set_software(int on)`

> Cabecera: Render por software (SDL_Renderer sin OpenGL): permite dibujar sin GPU ni ventana real (p.ej. con SDL_VIDEODRIVER=dummy). Solo con el backend SDL_RENDERER; hay que llamarla antes de bgc_gfx_set_mode().

<!-- contrato:Funciones:bgc_gfx_set_software -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

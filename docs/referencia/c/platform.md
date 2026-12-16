# platform

## Funciones

### `int bgc_platform_init(void)`

> Cabecera: Inicializa el subsistema de eventos de SDL, instala el filtro y registra en el dispatcher el hook que bombea los eventos (prioridad 5000, igual que BGD2). Lo hace bgc_init() con BGC_INIT_PLATFORM / BGC_INIT_INPUT.

<!-- contrato:Funciones:bgc_platform_init -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_platform_shutdown(void)`

<!-- contrato:Funciones:bgc_platform_shutdown -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_platform_is_initialized(void)`

<!-- contrato:Funciones:bgc_platform_is_initialized -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_platform_enable_event(uint32_t type)`

> Cabecera: SDL descarta todo evento que no este en la lista blanca. Los modulos (input, gfx...) habilitan los que necesitan. `type` son valores de SDL_EventType (p.ej. SDL_KEYDOWN = 0x300); solo se admiten tipos <= 0x1200 (como BGD2).

<!-- contrato:Funciones:bgc_platform_enable_event -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_platform_enable_event_range(uint32_t first, uint32_t last)`

<!-- contrato:Funciones:bgc_platform_enable_event_range -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_platform_event_enabled(uint32_t type)`

<!-- contrato:Funciones:bgc_platform_event_enabled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_platform_pump(void)`

> Cabecera: Pide a SDL que recoja los eventos pendientes (lo hace solo el hook, si se usa el dispatcher).

<!-- contrato:Funciones:bgc_platform_pump -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_set_auto_hooks(int on)`

> Cabecera: 0 = la plataforma, el input y los timers NO registran ganchos de frame: el llamador ejecuta cada paso en su orden (lo usa la capa BGD, cuyos handler_hooks marcan el orden). Hay que fijarlo antes de inicializarlos. Por defecto 1.

<!-- contrato:Funciones:bgc_set_auto_hooks -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

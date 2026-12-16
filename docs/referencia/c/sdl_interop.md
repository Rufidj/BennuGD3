# sdl_interop

## Funciones

### `struct SDL_RWops *bgc_file_rwops(bgc_file *fp)`

> Cabecera: SDL_RWops sobre un bgc_file (para SDL_image, SDL_mixer...). Cerrar el RWops cierra el fichero. NULL si falla.

<!-- contrato:Funciones:bgc_file_rwops -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_graph * bgc_gfx_bitmap_new( int64_t code, int64_t width, int64_t height, SDL_Surface * surface )`

> Cabecera: grafico nuevo a partir de una superficie (se copia); con surface == NULL, de width x height y sin contenido

<!-- contrato:Funciones:bgc_gfx_bitmap_new -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `SDL_PixelFormat * bgc_gfx_get_system_pixel_format( void )`

<!-- contrato:Funciones:bgc_gfx_get_system_pixel_format -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `SDL_BlendFactor bgc_gfx___Get_SDL_BlendFactor( int64_t factor )`

<!-- contrato:Funciones:bgc_gfx___Get_SDL_BlendFactor -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `SDL_BlendOperation bgc_gfx___Get_SDL_BlendOperation( int64_t operation )`

<!-- contrato:Funciones:bgc_gfx___Get_SDL_BlendOperation -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_thr_set_shadow_surface(bgc_thr_id *ctx, SDL_Surface *shadow)`

<!-- contrato:Funciones:bgc_gfx_thr_set_shadow_surface -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

# gfx_map

## Funciones

### `int bgc_gfx_map_put( bgc_graph * dest, bgc_graph * orig, int64_t x, int64_t y )`

> Cabecera: MAP_PUT: dibuja `orig` entero en `dest` en (x, y) (por su punto de control), sin transformar ni mezclar. 1 / 0.

<!-- contrato:Funciones:bgc_gfx_map_put -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_graphic_center( bgc_graph * gr, int64_t * x, int64_t * y )`

> Cabecera: Centro efectivo de un grafico (G_CENTER_X/Y de GRAPHIC_INFO): su punto de control 0, o el centro geometrico si no esta definido. Los punteros pueden ser NULL. Para fijarlo: bgc_gfx_bitmap_set_cpoint(gr, 0, x, y).

<!-- contrato:Funciones:bgc_gfx_graphic_center -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_map_block_copy( int64_t dest_file, int64_t dest_graph, int64_t dest_x, int64_t dest_y, int64_t file, int64_t graph, int64_t x, int64_t y, int64_t w, int64_t h, int64_t flags, uint8_t r, uint8_t g, uint8_t b, uint8_t alpha, int64_t blend_mode, bgc_custom_blendmode * custom_blendmode )`

> Cabecera: Copia el bloque (x, y, w, h) del grafico origen en (dest_x, dest_y) del destino (MAP_BLOCK_COPY). 1 si se hace, 0 si no.

<!-- contrato:Funciones:bgc_gfx_map_block_copy -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_load_image( const char * filename )`

> Cabecera: Carga un MAP o, si no lo es y bgdcore se compilo con SDL_image (BGC_WITH_IMAGE), cualquier imagen. Codigo o 0.

<!-- contrato:Funciones:bgc_gfx_load_image -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_map_save( bgc_graph * gr, const char * filename )`

> Cabecera: Guarda un grafico como imagen (MAP_SAVE). -1 si no se puede. Como en BGD2, el valor de exito depende del backend: con SDL_Renderer es el de IMG_SavePNG (0, requiere SDL_image); con sdl-gpu el de GPU_SaveImage (1).

<!-- contrato:Funciones:bgc_gfx_map_save -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_set_texture_quality( int64_t quality )`

> Cabecera: SET_TEXTURE_QUALITY. Con SDL_Renderer devuelve el resultado de SDL_SetHint; con sdl-gpu -1.

<!-- contrato:Funciones:bgc_gfx_set_texture_quality -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_map_set_palette( bgc_graph * gr, int first, int count, const bgc_color * colors )`

> Cabecera: Paletas (solo SDL_Renderer y graficos de 8 bits). 0 bien, -1 sin superficie o rango invalido, -2 no es de 8 bits. Con sdl-gpu no hacen nada y devuelven 0.

<!-- contrato:Funciones:bgc_gfx_map_set_palette -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_map_get_palette( bgc_graph * gr, int first, int count, bgc_color * colors )`

<!-- contrato:Funciones:bgc_gfx_map_get_palette -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

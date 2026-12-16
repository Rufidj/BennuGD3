# gfx_blit

## Funciones

### `int bgc_gfx_create_image_for_graph( bgc_graph * gr )`

<!-- contrato:Funciones:bgc_gfx_create_image_for_graph -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_prepare_renderer( bgc_graph * dest, bgc_region * clip, int64_t flags, bgc_blendmode * blend_mode )`

<!-- contrato:Funciones:bgc_gfx_prepare_renderer -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_blit( bgc_graph * dest, bgc_region * clip, double scrx, double scry, int64_t flags, int64_t angle, double scalex, double scaley, double centerx, double centery, bgc_graph * gr, bgc_rect * gr_clip, uint8_t alpha, uint8_t color_r, uint8_t color_g, uint8_t color_b, bgc_blendmode blend_mode, bgc_custom_blendmode * custom_blendmode )`

<!-- contrato:Funciones:bgc_gfx_blit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_get_bbox( bgc_region * dest, bgc_region * clip, double x, double y, int64_t flags, int64_t angle, double scalex, double scaley, double centerx, double centery, bgc_graph * gr, bgc_rect * map_clip )`

<!-- contrato:Funciones:bgc_gfx_get_bbox -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_texture_sync( bgc_graph * gr )`

> Cabecera: Deja la textura lista para usarla, desde el hilo principal. SDL_gpu: un grafico recien cargado vive en RAM (surface, sin textura) y aqui se sube. SDL_Renderer: sube los cambios hechos en RAM.

<!-- contrato:Funciones:bgc_gfx_texture_sync -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

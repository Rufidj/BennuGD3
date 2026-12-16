# gfx_text

## Funciones

### `int64_t bgc_gfx_text_new( int64_t fontid, int64_t x, int64_t y, int64_t centered, const char * text )`

<!-- contrato:Funciones:bgc_gfx_text_new -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_new2( int64_t fontid, int64_t x, int64_t y, int64_t z, int64_t centered, const char * text )`

<!-- contrato:Funciones:bgc_gfx_text_new2 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_new_var( int64_t fontid, int64_t x, int64_t y, int64_t centered, const void * var, int64_t type )`

<!-- contrato:Funciones:bgc_gfx_text_new_var -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_new_var2( int64_t fontid, int64_t x, int64_t y, int64_t z, int64_t centered, const void * var, int64_t type )`

<!-- contrato:Funciones:bgc_gfx_text_new_var2 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_move( int64_t textid, int64_t x, int64_t y )`

<!-- contrato:Funciones:bgc_gfx_text_move -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_move2( int64_t textid, int64_t x, int64_t y, int64_t z )`

<!-- contrato:Funciones:bgc_gfx_text_move2 -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_destroy( int64_t textid )`

<!-- contrato:Funciones:bgc_gfx_text_destroy -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_margintop( int64_t fontid, const unsigned char * text )`

<!-- contrato:Funciones:bgc_gfx_text_margintop -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_width( int64_t fontid, const unsigned char * text )`

<!-- contrato:Funciones:bgc_gfx_text_width -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_height( int64_t fontid, const unsigned char * text )`

<!-- contrato:Funciones:bgc_gfx_text_height -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_put( bgc_graph * dest, void * ptext, bgc_region * region, int64_t fontid, int64_t x, int64_t y, const unsigned char * text )`

<!-- contrato:Funciones:bgc_gfx_text_put -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_graph * bgc_gfx_text_bitmap( int64_t fontid, const char * text, int64_t centered )`

<!-- contrato:Funciones:bgc_gfx_text_bitmap -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_in_bitmap( bgc_graph * gr, int64_t fontid, int64_t x, int64_t y, const char * text, int64_t alignment )`

<!-- contrato:Funciones:bgc_gfx_text_in_bitmap -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_setrgba( int64_t textid, uint8_t r, uint8_t g, uint8_t b, uint8_t a )`

<!-- contrato:Funciones:bgc_gfx_text_setrgba -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_getrgba( int64_t textid, uint8_t * r, uint8_t * g, uint8_t * b, uint8_t * a )`

<!-- contrato:Funciones:bgc_gfx_text_getrgba -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void * bgc_gfx_text_alloc(void)`

<!-- contrato:Funciones:bgc_gfx_text_alloc -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_text_setrgba_ptext( void * t, uint8_t r, uint8_t g, uint8_t b, uint8_t a )`

<!-- contrato:Funciones:bgc_gfx_text_setrgba_ptext -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_text_getrgba_ptext( void * t, uint8_t * r, uint8_t * g, uint8_t * b, uint8_t * a )`

<!-- contrato:Funciones:bgc_gfx_text_getrgba_ptext -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

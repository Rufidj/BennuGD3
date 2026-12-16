# gfx_drawobj

## Funciones

### `bgc_drawing * bgc_gfx_drawing_point( int64_t x, int64_t y )`

> Cabecera: Creacion. Devuelven NULL si no hay memoria. Los puntos finales son absolutos.

<!-- contrato:Funciones:bgc_gfx_drawing_point -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_line( int64_t x1, int64_t y1, int64_t x2, int64_t y2 )`

<!-- contrato:Funciones:bgc_gfx_drawing_line -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_rectangle( int64_t x, int64_t y, int64_t w, int64_t h )`

<!-- contrato:Funciones:bgc_gfx_drawing_rectangle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_rectangle_filled( int64_t x, int64_t y, int64_t w, int64_t h )`

<!-- contrato:Funciones:bgc_gfx_drawing_rectangle_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_circle( int64_t x, int64_t y, int64_t radius )`

<!-- contrato:Funciones:bgc_gfx_drawing_circle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_circle_filled( int64_t x, int64_t y, int64_t radius )`

<!-- contrato:Funciones:bgc_gfx_drawing_circle_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_bezier( int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t x3, int64_t y3, int64_t x4, int64_t y4, int64_t level )`

<!-- contrato:Funciones:bgc_gfx_drawing_bezier -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_points( int64_t count, bgc_point * points )`

> Cabecera: Varias primitivas en un objeto. El array es del llamador: no se copia, debe vivir mientras exista el objeto y mover lo modifica. bgc_point y bgc_irect son enteros de 32 bits. `lines` une los puntos consecutivos. La posicion del objeto es la del primer elemento.

<!-- contrato:Funciones:bgc_gfx_drawing_points -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_lines( int64_t count, bgc_point * points )`

<!-- contrato:Funciones:bgc_gfx_drawing_lines -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_rectangles( int64_t count, bgc_irect * rects )`

<!-- contrato:Funciones:bgc_gfx_drawing_rectangles -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_rectangles_filled( int64_t count, bgc_irect * rects )`

<!-- contrato:Funciones:bgc_gfx_drawing_rectangles_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_arc( int64_t x, int64_t y, int64_t radius, int64_t start_angle, int64_t end_angle )`

<!-- contrato:Funciones:bgc_gfx_drawing_arc -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_arc_filled( int64_t x, int64_t y, int64_t radius, int64_t start_angle, int64_t end_angle )`

<!-- contrato:Funciones:bgc_gfx_drawing_arc_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_ellipse( int64_t x, int64_t y, int64_t rx, int64_t ry, int64_t degrees )`

<!-- contrato:Funciones:bgc_gfx_drawing_ellipse -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_ellipse_filled( int64_t x, int64_t y, int64_t rx, int64_t ry, int64_t degrees )`

<!-- contrato:Funciones:bgc_gfx_drawing_ellipse_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_sector( int64_t x, int64_t y, int64_t inner_radius, int64_t outer_radius, int64_t start_angle, int64_t end_angle )`

<!-- contrato:Funciones:bgc_gfx_drawing_sector -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_sector_filled( int64_t x, int64_t y, int64_t inner_radius, int64_t outer_radius, int64_t start_angle, int64_t end_angle )`

<!-- contrato:Funciones:bgc_gfx_drawing_sector_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_triangle( int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t x3, int64_t y3 )`

<!-- contrato:Funciones:bgc_gfx_drawing_triangle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_triangle_filled( int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t x3, int64_t y3 )`

<!-- contrato:Funciones:bgc_gfx_drawing_triangle_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_rectangle_round( int64_t x, int64_t y, int64_t w, int64_t h, int64_t radius )`

<!-- contrato:Funciones:bgc_gfx_drawing_rectangle_round -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_rectangle_round_filled( int64_t x, int64_t y, int64_t w, int64_t h, int64_t radius )`

<!-- contrato:Funciones:bgc_gfx_drawing_rectangle_round_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_polygon( int64_t num_vertices, float * vertices )`

> Cabecera: `vertices` (x,y por vertice) es del llamador: no se copia y debe vivir mientras exista el objeto. mover lo modifica.

<!-- contrato:Funciones:bgc_gfx_drawing_polygon -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_polygon_filled( int64_t num_vertices, float * vertices )`

<!-- contrato:Funciones:bgc_gfx_drawing_polygon_filled -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_drawing * bgc_gfx_drawing_polyline( int64_t num_vertices, float * vertices, int64_t close_loop )`

<!-- contrato:Funciones:bgc_gfx_drawing_polyline -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_destroy( bgc_drawing * d )`

> Cabecera: NULL no hace nada

<!-- contrato:Funciones:bgc_gfx_drawing_destroy -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_destroy_all( void )`

> Cabecera: NULL no hace nada

<!-- contrato:Funciones:bgc_gfx_drawing_destroy_all -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_move( bgc_drawing * d, int64_t x, int64_t y )`

> Cabecera: Lleva el primer punto a (x, y) y el resto de la figura con el.

<!-- contrato:Funciones:bgc_gfx_drawing_move -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_get_position( const bgc_drawing * d, int64_t * x, int64_t * y, int64_t * z )`

<!-- contrato:Funciones:bgc_gfx_drawing_get_position -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_set_z( bgc_drawing * d, int64_t z )`

<!-- contrato:Funciones:bgc_gfx_drawing_set_z -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_set_color( bgc_drawing * d, uint8_t r, uint8_t g, uint8_t b, uint8_t a )`

<!-- contrato:Funciones:bgc_gfx_drawing_set_color -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_set_blend_mode( bgc_drawing * d, int64_t blend_mode )`

<!-- contrato:Funciones:bgc_gfx_drawing_set_blend_mode -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_drawing_set_custom_blend( bgc_drawing * d, const bgc_custom_blendmode * custom )`

> Cabecera: pone BGC_BLEND_CUSTOM

<!-- contrato:Funciones:bgc_gfx_drawing_set_custom_blend -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `float bgc_gfx_drawing_set_thickness( bgc_drawing * d, float thickness )`

> Cabecera: pone BGC_BLEND_CUSTOM devuelve el anterior

<!-- contrato:Funciones:bgc_gfx_drawing_set_thickness -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `float bgc_gfx_drawing_get_thickness( const bgc_drawing * d )`

> Cabecera: devuelve el anterior

<!-- contrato:Funciones:bgc_gfx_drawing_get_thickness -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

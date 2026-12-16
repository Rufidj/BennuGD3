# gfx_mathobj

## Funciones

### `void bgc_gfx_advance( bgc_instance * o, double distance )`

> Cabecera: en la direccion de su angulo

<!-- contrato:Funciones:bgc_gfx_advance -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_xadvance( bgc_instance * o, int64_t angle, double distance )`

> Cabecera: en la direccion de su angulo

<!-- contrato:Funciones:bgc_gfx_xadvance -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_gfx_get_angle( const bgc_instance * a, const bgc_instance * b )`

> Cabecera: milesimas de grado; -1 si no se puede

<!-- contrato:Funciones:bgc_gfx_get_angle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_gfx_get_distance( bgc_instance * a, bgc_instance * b )`

> Cabecera: Distancia entre dos instancias. -1.0 si no se puede.

<!-- contrato:Funciones:bgc_gfx_get_distance -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_get_real_point( bgc_instance * o, double px, double py, double * x, double * y )`

> Cabecera: Posicion en pantalla del punto (px, py) del grafico del objeto. 1 si se calcula, 0 si no hay grafico.

<!-- contrato:Funciones:bgc_gfx_get_real_point -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_get_real_cpoint( bgc_instance * o, int64_t index, double * x, double * y )`

> Cabecera: Idem para el punto de control `index`. Si el punto no esta definido devuelve la posicion del objeto.

<!-- contrato:Funciones:bgc_gfx_get_real_cpoint -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_get_real_box_vertex( bgc_instance * o, bgc_graph * graph, int64_t code, double * vertices, int64_t * radius )`

> Cabecera: Vertices en pantalla de la caja `code` del grafico (NULL = grafico del objeto); code -1 = caja virtual del objeto. Caja rectangular: 8 doubles (4 vertices). Circulo: 2 doubles (centro) y *radius. 1 bien, 0 si no existe.

<!-- contrato:Funciones:bgc_gfx_get_real_box_vertex -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_gfx_instance_region_out( bgc_instance * o, int64_t region )`

> Cabecera: REGION_OUT: 1 si la caja del grafico del objeto queda fuera de la region (en un objeto de scroll, ajustada al primer scroll activo de su cnumber). 0 si esta dentro, o si no hay grafico o la region no existe.

<!-- contrato:Funciones:bgc_gfx_instance_region_out -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

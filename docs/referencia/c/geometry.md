# geometry

## Funciones

### `int bgc_intersect_circle_circle(double cx1, double cy1, double r1, double cx2, double cy2, double r2, double *ix1, double *iy1, double *ix2, double *iy2)`

> Cabecera: Circulo-circulo. Devuelve 0, 1 (tangentes: solo ix1,iy1) o 2 intersecciones. Circulos concentricos: 0.

<!-- contrato:Funciones:bgc_intersect_circle_circle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_intersect_segment_segment(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, double *ix, double *iy)`

> Cabecera: Segmento (x1,y1)-(x2,y2) con segmento (x3,y3)-(x4,y4). Devuelve 1 si se cortan (punto en ix,iy), 0 si no (incluye paralelos y colineales).

<!-- contrato:Funciones:bgc_intersect_segment_segment -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_intersect_segment_circle(double x1, double y1, double x2, double y2, double cx, double cy, double r, double *xa, double *ya, double *xb, double *yb)`

> Cabecera: Segmento con circulo. Devuelve 0, 1 o 2 puntos (xa,ya) y (xb,yb).

<!-- contrato:Funciones:bgc_intersect_segment_circle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_parallel_through_point(double x1, double y1, double x2, double y2, double px, double py, double *x4, double *y4, double *x5, double *y5)`

> Cabecera: Paralela a la recta (x1,y1)-(x2,y2) por el punto (px,py): devuelve el segmento (x4,y4)-(x5,y5) y la distancia entre rectas. Recta degenerada: devuelve el segmento original y 0.

<!-- contrato:Funciones:bgc_parallel_through_point -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_orthogonal_projection(double x1, double y1, double x2, double y2, double px, double py, double *projx, double *projy)`

> Cabecera: Proyeccion ortogonal de (px,py) sobre la recta (x1,y1)-(x2,y2): devuelve la distancia y el pie (projx,projy).

<!-- contrato:Funciones:bgc_orthogonal_projection -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

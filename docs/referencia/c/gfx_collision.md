# gfx_collision

## Funciones

### `int64_t bgc_gfx_collision( bgc_instance * my, int64_t id )`

> Cabecera: Colision de `my` con: -1 el raton, 0 cualquier objeto, un id de objeto (>= BGC_FIRST_INSTANCE_ID), u otro valor = tipo de objeto. Es un iterador: devuelve el id del objeto con el que colisiona (1 con el raton) y, si se vuelve a llamar con el mismo argumento, sigue por la siguiente colision; 0 cuando no hay mas. `my` necesita render y collider (bgc_instance_attach_collider); el estado y el resultado estan en su bgc_collider. Sin collider devuelve 0.

<!-- contrato:Funciones:bgc_gfx_collision -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_gfx_collision_reset( bgc_instance * my )`

> Cabecera: El dispatcher lo llama antes de ejecutar cada objeto RUNNING con render (como BGD2): el recorrido no pasa de un frame a otro. Quien ejecute objetos sin el dispatcher (bgc_run) debe llamarlo.

<!-- contrato:Funciones:bgc_gfx_collision_reset -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

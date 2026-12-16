# timer

## Funciones

### `int64_t bgc_ticks( void )`

> Cabecera: Milisegundos desde que arranco el motor (el reloj de los timers).

<!-- contrato:Funciones:bgc_ticks -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_timers_bind( int64_t *array )`

> Cabecera: Usa `array` (BGC_MAX_TIMERS valores) en lugar de bgc_timers: la capa BGD le pasa la variable global TIMER[] del DCB para que el motor la lea y escriba sin copias. NULL vuelve a bgc_timers.

<!-- contrato:Funciones:bgc_timers_bind -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_timers_reset( void )`

<!-- contrato:Funciones:bgc_timers_reset -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_timers_advance( void )`

<!-- contrato:Funciones:bgc_timers_advance -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

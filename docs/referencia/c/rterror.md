# rterror

## Funciones

### `int bgc_rt_error_raise(int64_t code, const char *message)`

> Cabecera: Errores de ejecucion que salen de una funcion de modulo o del core (no de una instruccion del programa). bgc_rt_error_raise() NO termina el proceso: registra el error (ERROR_CODE() / ERROR_MESSAGE()), lo deja "pendiente" y devuelve 1; quien lo llama debe abandonar la operacion con un valor neutro y volver. Quien ejecuta el programa lo trata en cuanto puede: - el interprete, justo despues de cada llamada a una funcion de modulo: si el proceso tiene handler (ONERROR: / ON ERROR ...) salta a el (igual que una division por cero); si no, es fatal ("ERROR: Runtime error in proceso(id) - mensaje", salida 0, como siempre); - el codigo nativo, con bgdn_check_error() (bgdcore/native.h) despues de las llamadas a modulos que puedan fallar; - en cualquier caso, al final del frame (bgc_run_frame_hooks) lo que siga pendiente es fatal: un error de modulo nunca pasa en silencio.

<!-- contrato:Funciones:bgc_rt_error_raise -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_rt_error_pending(void)`

> Cabecera: 1 si hay un error sin tratar

<!-- contrato:Funciones:bgc_rt_error_pending -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_rt_error_clear_pending(void)`

> Cabecera: 1 si hay un error sin tratar lo llama quien lo trata

<!-- contrato:Funciones:bgc_rt_error_clear_pending -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_rt_error_flush(void)`

> Cabecera: lo llama quien lo trata si queda uno pendiente: mensaje por stderr y exit(0)

<!-- contrato:Funciones:bgc_rt_error_flush -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_fatal_message(const char *message)`

> Cabecera: Error fatal: el mensaje sale por stderr y, si la plataforma puso un destino (PS4: crash.log), tambien alli. No termina.

<!-- contrato:Funciones:bgc_fatal_message -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_fatal_set_report(void (*report)(const char *message))`

<!-- contrato:Funciones:bgc_fatal_set_report -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_rt_error_set(int64_t code, const char *message)`

<!-- contrato:Funciones:bgc_rt_error_set -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_rt_error_code(void)`

<!-- contrato:Funciones:bgc_rt_error_code -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `const char *bgc_rt_error_message(void)`

<!-- contrato:Funciones:bgc_rt_error_message -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

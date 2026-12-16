# instance

## Funciones

### `bgc_instance *bgc_instance_create(const bgc_instance_desc *desc)`

> Cabecera: Crea una instancia: status RUNNING, frame_percent 0, priority 0, enganchado al padre. NULL si no hay ids libres (maximo 65.536 vivos), si falta `exec`, si el core no esta inicializado o si no hay memoria (ver bgc_last_error). NO ejecuta la instancia: para la ejecucion sincrona de BGD2 llamar despues a bgc_instance_exec().

<!-- contrato:Funciones:bgc_instance_create -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_instance_destroy(bgc_instance *obj)`

> Cabecera: Destruye la instancia y reengancha la jerarquia. Seguro durante una pasada del dispatcher, incluida la instancia en ejecucion. El puntero queda invalido.

<!-- contrato:Funciones:bgc_instance_destroy -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_instance_exec(bgc_instance *obj)`

> Cabecera: Ejecuta la instancia ahora, de forma sincrona y reentrante (equivale a instance_go). No pasa por on_pre_exec; aplica lo que devuelva el callback igual que el dispatcher. Devuelve 0, o -1 si obj es NULL.

<!-- contrato:Funciones:bgc_instance_exec -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_instance_spawn(const bgc_instance_desc *desc)`

> Cabecera: bgc_instance_create + bgc_instance_exec en una llamada (como llamar a un proceso en BGD: se ejecuta ya, hasta su primer frame). Devuelve el ID de la instancia, o -1 si falla la creacion (el motivo, en bgc_last_error). El ID es valido aunque la instancia termine en esa primera ejecucion: bgc_instance_get(id) devuelve NULL si ya no existe. Se devuelve el id y no el puntero porque el puntero puede quedar invalido durante la ejecucion.

<!-- contrato:Funciones:bgc_instance_spawn -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_instance_reprioritize(bgc_instance *obj)`

> Cabecera: Recoloca la instancia en su cubo de prioridad ya (equivale a instance_dirty). Normalmente no hace falta: un cambio de h->priority se aplica solo al completarse el frame.

<!-- contrato:Funciones:bgc_instance_reprioritize -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_get(int64_t id)`

> Cabecera: NULL si el id no existe o esta fuera de rango

<!-- contrato:Funciones:bgc_instance_get -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_instance_exists(const bgc_instance *obj)`

> Cabecera: NULL si el id no existe o esta fuera de rango 1 si el puntero es una instancia viva

<!-- contrato:Funciones:bgc_instance_exists -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `size_t bgc_instance_count(void)`

> Cabecera: 1 si el puntero es una instancia viva

<!-- contrato:Funciones:bgc_instance_count -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_father(const bgc_instance *obj)`

<!-- contrato:Funciones:bgc_instance_father -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_son(const bgc_instance *obj)`

> Cabecera: el hijo mas joven

<!-- contrato:Funciones:bgc_instance_son -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_bigbro(const bgc_instance *obj)`

> Cabecera: el hijo mas joven

<!-- contrato:Funciones:bgc_instance_bigbro -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_smallbro(const bgc_instance *obj)`

<!-- contrato:Funciones:bgc_instance_smallbro -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_first(void)`

> Cabecera: Recorrido de todas las instancias, de la mas nueva a la mas antigua. Es seguro destruir `obj` al procesarlo si antes se guardo el siguiente.

<!-- contrato:Funciones:bgc_instance_first -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_next(const bgc_instance *obj)`

<!-- contrato:Funciones:bgc_instance_next -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_get_id(bgc_instance *me, int64_t type)`

> Cabecera: GET_ID de BGD2: cada llamada devuelve el id de la siguiente instancia viva; 0 cuando no quedan. El recorrido es propio de `me` y se reinicia cada vez que el dispatcher la ejecuta (cada FRAME). type != 0: instancias de ese tipo, sin incluir a `me`. Tras devolver 0, la siguiente llamada empieza de nuevo. type == 0: todas, incluida `me`. Tras devolver 0 sigue devolviendo 0 hasta el siguiente FRAME. Si la instancia que tocaba ya no existe, el recorrido termina. /

<!-- contrato:Funciones:bgc_get_id -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_exists(int64_t target)`

> Cabecera: EXISTS de BGD2: `target` es un id o un tipo (!= 0); 1 si hay alguna viva (RUNNING, SLEEPING o FROZEN).

<!-- contrato:Funciones:bgc_exists -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_first_by_type(int64_t type)`

> Cabecera: Recorrido por tipo (de la mas nueva a la mas antigua).

<!-- contrato:Funciones:bgc_instance_first_by_type -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `bgc_instance *bgc_instance_next_by_type(const bgc_instance *obj)`

<!-- contrato:Funciones:bgc_instance_next_by_type -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_instance_is_alive(const bgc_instance *obj)`

> Cabecera: 1 si status tiene RUNNING, SLEEPING o FROZEN (el "exists"/"get_id" de BGD).

<!-- contrato:Funciones:bgc_instance_is_alive -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_signal(int64_t target, int64_t sig, const bgc_instance *caller)`

> Cabecera: Envia una senal. `target`: BGC_ALL_INSTANCES (todos menos `caller`), un tipo (< BGC_FIRST_INSTANCE_ID) o un id. `sig`: BGC_SIGNAL_{KILL,WAKEUP,SLEEP,FREEZE} [+ BGC_SIGNAL_FORCE] [+ BGC_SIGNAL_TREE]. Devuelve lo mismo que SIGNAL() de BGD2: 0 para todos/tipo, 1 para un id (exista o no, sea valida o no). Rarezas de BGD2 conservadas: KILL sin TREE sobreescribe status (pierde PAUSED/WAITING); el resto conserva WAITING y PAUSED; una instancia que ignora una senal TREE igualmente la propaga a sus hijos; solo se actua sobre instancias vivas (RUNNING/SLEEPING/FROZEN).

<!-- contrato:Funciones:bgc_signal -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_signal_action(bgc_instance *obj, int64_t sig, int64_t action)`

> Cabecera: Fija ignorar/por defecto (BGC_SIGNAL_IGN / DFL) para una senal base (sin FORCE; con o sin TREE). Devuelve 1.

<!-- contrato:Funciones:bgc_signal_action -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_signal_action_target(int64_t target, int64_t sig, int64_t action)`

> Cabecera: Igual, sobre BGC_ALL_INSTANCES (todos, incluido el llamador), un tipo o un id. Devuelve 0 / 0 / 1.

<!-- contrato:Funciones:bgc_signal_action_target -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_let_me_alone(bgc_instance *me)`

> Cabecera: LET_ME_ALONE: mata a todas las demas instancias que no esten DEAD (conservando WAITING) y deja a `me` en RUNNING si estaba vivo.

<!-- contrato:Funciones:bgc_let_me_alone -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_pause_all(const bgc_instance *except)`

> Cabecera: PAUSE()/RESUME(): marcan/desmarcan PAUSED_MASK en todos (pause: menos `except`) y fijan bgc_system_paused().

<!-- contrato:Funciones:bgc_pause_all -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_resume_all(void)`

<!-- contrato:Funciones:bgc_resume_all -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_system_paused(void)`

<!-- contrato:Funciones:bgc_system_paused -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_frame_hook_add(int64_t priority, bgc_hook_fn fn, void *userdata)`

> Cabecera: Hooks de frame: se ejecutan cuando se completa un frame, por prioridad DESCENDENTE (a igual prioridad, en orden de registro). Los sistemas del core (eventos, espera, dibujo...) se registran asi.

<!-- contrato:Funciones:bgc_frame_hook_add -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_frame_hook_remove(bgc_hook_fn fn, void *userdata)`

<!-- contrato:Funciones:bgc_frame_hook_remove -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_run_frame_hooks(void)`

> Cabecera: Ejecuta los hooks de frame ahora. Reentrante (el depurador de BGD2 lo usa desde dentro de exec).

<!-- contrato:Funciones:bgc_run_frame_hooks -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_run(void)`

> Cabecera: Ejecuta el bucle principal hasta que no queden instancias o se llame a bgc_quit. Devuelve el codigo de salida. Ver docs/bgd3/EXEC_CONTRACT.md para el algoritmo exacto.

<!-- contrato:Funciones:bgc_run -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_quit(int64_t exit_code)`

<!-- contrato:Funciones:bgc_quit -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_quit_requested(void)`

<!-- contrato:Funciones:bgc_quit_requested -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_frame_completed(void)`

> Cabecera: 1 mientras se ejecutan los hooks del frame completado

<!-- contrato:Funciones:bgc_frame_completed -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `void bgc_get_stats(bgc_stats *out)`

<!-- contrato:Funciones:bgc_get_stats -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

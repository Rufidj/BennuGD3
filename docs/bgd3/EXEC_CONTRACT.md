# BGD3 - Contrato de `exec` y del dispatcher

Especificación del modelo de objetos y del planificador de `libbgd3core`, derivada del comportamiento real de BGD2
(`bgdapps/bgdrtm/interpreter.c:82` `instance_go_all`, `instance.c`, `OP_PROC_CALL`). Implementación: `bgdcore/src/instance/dispatcher.c` (API en `bgdcore/include/bgdcore/instance.h`). Test:
`bgdcore/tests/test_instance.c`, que compara con una traza de BGD2 (`tests/data/trace/`).

## 1. Cabecera del objeto

Los primeros 88 bytes de `bgc_instance` son 11 `int64` con el layout de `bgdapps/include/offsets.h`
(`id, type, frame_percent, status, saved_status, saved_priority, father, son, smallbro, bigbro, priority`).
Un proceso BGD y un objeto C comparten esa cabecera sin copia. El resto del objeto (listas, callbacks, `user`) es
interno del core. `father/son/smallbro/bigbro` son **ids**, no punteros: los scripts los leen.

## 2. Qué hace el dispatcher con cada estado

El core trata `status` como una máscara; solo conoce estas reglas:

| `status` | ¿Ejecuta `exec`? | ¿Llama `on_pre_exec`? |
|---|---|---|
| exactamente `RUNNING` | sí | **sí** |
| `KILLED` o `DEAD` puros (sin ningún otro bit) | sí | no |
| cualquier otro bit (`SLEEPING`, `FROZEN`, `PAUSED_MASK`, `WAITING_MASK`) | no, se salta | no |

Regla exacta de BGD2: `if status == RUNNING → pre_exec + exec; else if (status & ~(KILLED|DEAD)) → saltar; else → exec sin pre_exec`.
Nota: `KILLED|WAITING` tiene el bit `WAITING` y por tanto se **salta**; `signal()` de BGD2 conserva `WAITING` al matar
(`status = (status & WAITING) | KILLED`), y el objeto muere cuando el padre despierta.

Solo se ejecuta un objeto si además `frame_percent < 100`.

## 3. Algoritmo de pasadas

```
mientras existan objetos:
    pasada: recorrer objetos de MAYOR a MENOR priority; dentro del mismo priority, el MÁS NUEVO primero (LIFO)
        si frame_percent < 100 y estado ejecutable (sección 2):
            [on_pre_exec si RUNNING]; exec(obj); n_ejecutados++
            si must_exit → terminar
    si n_ejecutados == 0:                      ← "frame completo"
        para cada objeto (lista general, el más nuevo primero):
            saved_status = status
            si status ∈ {DEAD, KILLED, RUNNING} (valor exacto): frame_percent -= 100
            si last_priority != priority: reencolar en el cubo nuevo; saved_priority = priority
        si no quedan objetos → terminar
        ejecutar hooks de frame por prioridad descendente
        si must_exit → terminar
```

Consecuencias que el código debe respetar:

- **El cambio de `priority` es diferido:** se aplica al completar el frame, no al asignarlo.
- **`frame(n)` suma `n` a `frame_percent`.** Con `n < 100` el objeto vuelve a ejecutarse en otra pasada del mismo
  frame; con 100 se salta hasta el final del frame. Un objeto dormido/congelado/en espera/pausado se salta y no consume `frame_percent` (al completar el frame solo se resta 100 a los de estado exacto `RUNNING`, `KILLED` o `DEAD`).
- **Un frame necesita al menos 2 pasadas** (la última no ejecuta nada).
- Un objeto creado **durante** una pasada se inserta en la cabeza del cubo de prioridad 0: solo se visita en la pasada
  en curso si el iterador aún no ha llegado a ese cubo (el recorrido va de mayor a menor prioridad).
- Los rangos `priority` se acotan a `[-32768, 32767]`; el índice del cubo es `(priority + 32768) & 0xffff`.

## 4. Creación de objetos

1. Asignar `id` (secuencia que busca hueco; rango `0x10000..0x1ffff` en BGD2). Si no hay hueco, error (`-1`).
2. `status = RUNNING`, `frame_percent = 0`, `priority = 0`.
3. Enganchar a la jerarquía: `father = padre.id`; el hijo más joven anterior pasa a ser su `bigbro` (y éste su `smallbro`);
   `padre.son = id`.
4. Insertar en la cabeza de la lista general y del cubo de prioridad 0.
5. Llamar `on_create`.

**Ejecución síncrona al crear (importante).** En BGD2, llamar a un proceso ejecuta al hijo **de inmediato**, dentro de
la ejecución del padre y **fuera del dispatcher**, hasta su primer `FRAME` (`OP_PROC_CALL` → `instance_go(i)`).
Después el hijo ya tiene `frame_percent = 100` y no vuelve a ejecutarse hasta el siguiente frame. Por tanto:

- El core expone una función para ejecutar un objeto de forma síncrona (`exec(obj)` directo). Debe poder llamarse de
  forma **reentrante** desde dentro de otro `exec`.
- `on_pre_exec` **no** se llama en esa ejecución síncrona (solo el dispatcher lo llama, y solo con `RUNNING`).
- La espera del padre (`STATUS_WAITING_MASK`, `called_by`, valor de retorno de funciones) es **semántica del intérprete,
  no del core**. El core solo ve bits de `status`.

## 5. Destrucción

- Antes de `on_destroy` el estado se fuerza a `RUNNING` (los hooks lo ven así).
- Se reengancha la jerarquía: `bigbro.smallbro = smallbro`, `smallbro.bigbro = bigbro`; si era el hijo más joven,
  `padre.son = bigbro`.
- **Debe ser seguro destruir cualquier objeto, incluido el que se está ejecutando, durante una pasada.** El iterador
  ya apunta al siguiente cuando se llama a `exec`, y si se destruye justo el que apunta el iterador, éste avanza
  (`instance_remove_from_list_by_priority`). El dispatcher no toca el objeto después de `exec` (solo cuenta ejecuciones).
- Un objeto `KILLED` simplemente se destruye al visitarlo (el `exec` de la capa 2 sale a `break_all` sin ejecutar código).

## 6. `exec`, hooks y `must_exit`

- `exec(obj)`: es la **única** forma de dar tiempo de ejecución a un objeto. Modifica la cabecera directamente
  (`frame_percent += n`, `status`, etc.). Puede crear y destruir objetos.
- Hooks de frame: lista ordenada por prioridad descendente, se ejecutan al completarse el frame. Deben poder invocarse
  también **desde dentro de `exec`** (el depurador de BGD2 los llama en bucle mientras la consola está abierta,
  `interpreter.c:230`). Exponer `bgc_run_frame_hooks()`.
- `bgc_quit(code)` (`must_exit`/`exit_value`): el dispatcher deja de ejecutar objetos en cuanto vuelve el `exec` actual
  y tras cada tanda de hooks.

## 7. Correspondencia con los hooks de BGD2

| Hook BGD2 | Dónde vive en BGD3 |
|---|---|
| `handler_hooks` (prioridad) | Hooks/sistemas de frame del core (eventos, espera, dibujo) y de la capa 2 |
| `process_exec_hook` | `on_pre_exec` del dispatcher (solo `RUNNING`) |
| `instance_create_hook` / `instance_destroy_hook` | `on_create` / `on_destroy` |
| `instance_pre_execute_hook` / `instance_pos_execute_hook` | **Capa 2**, dentro de su `exec` (se llaman en cada `instance_go`, incluida la síncrona; `pos` no si el objeto murió) |
| `module_initialize` / `module_finalize` | Capa 2 (carga de módulos) |

## 8. Lo que queda en la capa 2

`called_by` y la espera de padre/función, `ONEXIT` (estado `DEAD` y salto a `exitcode`), pila y `codeptr`,
`first_run`, depurador, el wake-up del padre al `FRAME`/`END` del hijo.

## 9. API que el core debe ofrecer además (derivado de los módulos)

- `bgc_instance_get(id)`, `bgc_exists(ptr)` (BGD2 usa `instance_exists` tras la ejecución síncrona: el hijo pudo morir).
- Iteración: por lista general, por tipo con contexto (`instance_get_by_type`), por jerarquía. Necesaria para el depurador.
- Señales sobre árbol (`signal`, `signal_action`, `let_me_alone`, `proc_pause/resume`):
  `bgc_signal*`, `bgc_let_me_alone`, `bgc_pause_all`. `signal_action` es estado del objeto (`signal_mask`).
- Duplicado de objeto (`instance_duplicate`): `BGC_INSTANCE_INHERIT` en `bgc_instance_create`.

## 10. Límites

- Sin test: `DEAD`/`ONEXIT` (lógica de la capa 2), `instance_duplicate` e interacción con el depurador.
- Ids: rango `0x10000..0x1ffff` (65.536 objetos vivos como máximo).

## 11. Desviaciones deliberadas respecto a BGD2 (en `libbgd3core`)

| Tema | BGD2 | libbgd3core | Motivo |
|---|---|---|---|
| Búsqueda por id | `instance_get(id)` usa `id & 0xffff`: `get(5)` devuelve el objeto `0x10005` | `bgc_instance_get` devuelve `NULL` fuera de `0x10000..0x1ffff` | El alias es un accidente del hash; la capa 2 puede imitarlo si algún DCB lo necesitara |
| Búsqueda por tipo | Recorre el cubo del hash sin comparar el tipo (tipos que coinciden módulo 65536 se mezclan) | Compara el tipo | Corrección |
| Crear | `instance_new` solo crea; la ejecución síncrona la hace el opcode | `bgc_instance_create` solo crea; `bgc_instance_exec` la hace la capa 2/usuario | Igual comportamiento, API explícita |
| Cabecera | Los campos no tocados (`frame_percent`, `priority`, `saved_*`) vienen de la plantilla de locals | `bgc_instance_create` escribe los 11 campos (a 0, `status = RUNNING`) | Una cabecera externa puede venir sin inicializar |
| Padre | Se asume válido | Debe ser un objeto vivo (si no, `NULL` + error) | Evita punteros colgantes |
| `frame_completed` | Queda a 1 hasta la siguiente vuelta | Vale 1 solo mientras se ejecutan los hooks del frame | Semántica más clara |

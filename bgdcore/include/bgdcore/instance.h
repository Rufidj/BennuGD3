/*
 * libbgdcore - instancias y dispatcher.
 *
 * Una instancia es la unidad de planificacion: puede ser un proceso virtual (sin graficos) o tener
 * componentes. El dispatcher recorre las instancias por prioridad y llama a su callback `exec`.
 * La semantica replica la de BGD2 (docs/bgd3/EXEC_CONTRACT.md), verificada contra BGD2 real.
 *
 * v1: estado global unico (bgc_init / bgc_shutdown). No es thread-safe.
 */
#ifndef BGDCORE_INSTANCE_H
#define BGDCORE_INSTANCE_H

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/header_layout.h>

BGC_BEGIN_DECLS

/* ---- estados (valores identicos a bgdapps/include/commons_defs.h de BGD2) ----------------- */
#define BGC_STATUS_DEAD          0x0001
#define BGC_STATUS_KILLED        0x0002
#define BGC_STATUS_RUNNING       0x0004
#define BGC_STATUS_SLEEPING      0x0008
#define BGC_STATUS_FROZEN        0x0010
#define BGC_STATUS_PAUSED_MASK   0x4000
#define BGC_STATUS_WAITING_MASK  0x8000

/* ---- ids y prioridades (compatibles con BGD2) ------------------------------------------- */
#define BGC_FIRST_INSTANCE_ID  0x00010000
#define BGC_LAST_INSTANCE_ID   0x0001ffff     /* 65.536 instancias como maximo */
#define BGC_MIN_PRIORITY     (-32768)
#define BGC_MAX_PRIORITY     32767

/*
 * Cabecera de la instancia: 11 x int64 con el layout EXACTO de los locals predefinidos de un proceso BGD
 * (bgdapps/include/offsets.h). Un proceso BGD coloca esta cabecera al inicio de su `locdata`, de modo que
 * planificacion, jerarquia y scripts comparten la misma memoria (cero copia).
 * father/son/smallbro/bigbro son IDS, no punteros (los scripts los leen).
 */
typedef struct bgc_header {
    BGC_HEADER_ID_FIELDS(BGC_LAYOUT_AS_C)         /* id: offset 0 */
    BGC_HEADER_RESERVED_FIELDS(BGC_LAYOUT_AS_C)   /* type, frame_percent, status, saved_status, saved_priority: 8..40 */
    BGC_HEADER_TAIL_FIELDS(BGC_LAYOUT_AS_C)       /* father, son, smallbro, bigbro, priority: 48..80 */
} bgc_header;

BGC_STATIC_ASSERT(sizeof(int64_t) == 8, int64_size);
BGC_STATIC_ASSERT(offsetof(bgc_header, id)             ==  0, hdr_id);
BGC_STATIC_ASSERT(offsetof(bgc_header, type)           ==  8, hdr_type);
BGC_STATIC_ASSERT(offsetof(bgc_header, frame_percent)  == 16, hdr_frame_percent);
BGC_STATIC_ASSERT(offsetof(bgc_header, status)         == 24, hdr_status);
BGC_STATIC_ASSERT(offsetof(bgc_header, saved_status)   == 32, hdr_saved_status);
BGC_STATIC_ASSERT(offsetof(bgc_header, saved_priority) == 40, hdr_saved_priority);
BGC_STATIC_ASSERT(offsetof(bgc_header, father)         == 48, hdr_father);
BGC_STATIC_ASSERT(offsetof(bgc_header, son)            == 56, hdr_son);
BGC_STATIC_ASSERT(offsetof(bgc_header, smallbro)       == 64, hdr_smallbro);
BGC_STATIC_ASSERT(offsetof(bgc_header, bigbro)         == 72, hdr_bigbro);
BGC_STATIC_ASSERT(offsetof(bgc_header, priority)       == 80, hdr_priority);
BGC_STATIC_ASSERT(sizeof(bgc_header) == 88, hdr_size);

typedef struct bgc_instance bgc_instance;

/*
 * Callbacks de instancia. `exec` es obligatorio; el resto opcionales.
 *
 * `exec` y `on_exit` devuelven cuanto consumen del frame, en porcentaje (se suma a h->frame_percent):
 *      100       FRAME
 *       50       FRAME(50): vuelve a ejecutarse una vez mas en este frame
 *        0       volver a ejecutar en este mismo frame (si siempre devuelve 0, el frame no termina)
 *   BGC_END      he terminado: en `exec` pasa a `on_exit`; en `on_exit` la instancia se destruye
 * Para escribir FRAME dentro de la logica (bucles, etc.) ver <bgdcore/process.h>.
 *
 * Muerte de una instancia (como el ONEXIT de BGD2): cuando `exec` devuelve BGC_END o la matan (KILL), pasa a DEAD y se
 * ejecuta `on_exit` en esa misma pasada (puede durar varios frames devolviendo consumo); despues se destruye. Mientras
 * esta DEAD no cuenta como viva (bgc_instance_is_alive) y las senales no le afectan. bgc_instance_destroy() y
 * bgc_shutdown() la retiran directamente: solo se llama a `on_destroy`.
 */
typedef int  (*bgc_instance_fn)(bgc_instance *obj);   /* exec, on_exit */
typedef void (*bgc_instance_cb)(bgc_instance *obj);   /* on_create, on_pre_exec, on_destroy */

#define BGC_END INT_MIN

/*
 * Instancia. Los campos publicos se pueden leer y (h->..., user, callbacks) escribir.
 * Los campos con prefijo `_` son privados del core: no tocarlos.
 */
struct bgc_instance {
    /* ---- lo que el dispatcher lee en cada pasada: primera linea de cache ---- */
    bgc_header   *h;           /* cabecera: interna (_own) o memoria externa del llamador */
    bgc_instance *_next_prio;  /* privado: cubo de prioridad */
    bgc_instance_fn exec;        /* da tiempo de ejecucion a la instancia */
    bgc_instance_cb on_pre_exec; /* solo el dispatcher, y solo con status == RUNNING exacto */
    bgc_instance *_next;         /* privado: lista general (mas nuevo primero) */
    int64_t       _last_priority; /* privado */
    void         *collider;    /* componente de colision (bgc_collider *) o NULL */
    void         *user;        /* puntero opaco de la capa superior (en BGD: el INSTANCE) */
    void         *render;      /* componente de render (bgc_render *, ver bgdcore/gfx/state.h) o NULL */
    uint8_t       _manual, _exiting, _free_header;
    uint8_t       _scan_dirty;   /* privado: hay un recorrido de bgc_get_id que reiniciar */

    /* ---- el resto ---- */
    bgc_instance_fn on_exit;     /* limpieza al morir (ONEXIT). Durante on_exit la instancia NO se dibuja (como el ONEXIT de BGD2): un efecto de muerte, como una explosion, tiene que ser otra instancia */
    bgc_instance_cb on_create;
    bgc_instance_cb on_destroy;  /* se llama con la instancia aun valido y status forzado a RUNNING */
    int64_t       signal_mask; /* bits BGC_SMASK_*: senales que este instancia ignora (ver bgc_signal_action) */
    void         *resume;      /* punto de reanudacion de BEGIN/FRAME (bgdcore/process.h); NULL = desde el principio */

    /* ---- privado ---- */
    bgc_header    _own;
    bgc_instance *_prev;
    bgc_instance *_prev_prio;
    bgc_instance *_next_type, *_prev_type;       /* lista por tipo */
    bgc_instance *_next_ptr, *_prev_ptr;         /* hash por puntero (bgc_instance_exists) */
    uint64_t      _serial;                       /* distingue esta instancia de otra posterior en la misma memoria */
    /* recorrido de bgc_get_id */
    int64_t       _scan_type, _scan_last;
    bgc_instance *_scan_next;
    uint64_t      _scan_serial;
    int           _scan_state;
    void         *_owned;                        /* memoria que el motor libera con la instancia (bgc_gfx_instance_create) */
};

/* desc.flags */
#define BGC_INSTANCE_INHERIT  0x0001  /* duplicado (fork): `header` ya contiene una COPIA de la cabecera de `father`.
                                       Se conservan type, frame_percent, saved_* y priority; se asignan id, jerarquia
                                       y status = RUNNING, y se hereda signal_mask. Requiere header y father. */
#define BGC_INSTANCE_OWN_HEADER  0x0004 /* el core libera `header` (free) al final de bgc_instance_destroy (debe venir de malloc/calloc). Lo usa el codigo
                                       generado por `bgdc -t c`, cuyas variables locales viven en el bloque de la cabecera. */
#define BGC_INSTANCE_MANUAL_EXIT 0x0002 /* la capa superior gestiona la muerte (el interprete: su ONEXIT es bytecode): `exec`
                                       se llama tambien con la instancia KILLED o DEAD, y no se usa `on_exit`. */

typedef struct bgc_instance_desc {
    uint32_t       flags;       /* BGC_INSTANCE_* */
    int64_t        type;
    bgc_instance    *father;      /* NULL = sin padre */
    bgc_header    *header;      /* NULL = cabecera interna. Si no: memoria del llamador (p.ej. locdata de BGD).
                                   Solo se escriben los 11 campos de la cabecera; debe seguir valida hasta que
                                   bgc_instance_destroy() retorne (el llamador la libera DESPUES). */
    void          *user;
    bgc_instance_fn  exec;        /* obligatorio */
    bgc_instance_cb  on_create;
    bgc_instance_cb  on_pre_exec;
    bgc_instance_cb  on_destroy;
    bgc_instance_fn  on_exit;
} bgc_instance_desc;

/* ---- ciclo de vida --------------------------------------------------------------------- */

/* Crea una instancia: status RUNNING, frame_percent 0, priority 0, enganchado al padre. NULL si no hay ids
 * libres (maximo 65.536 vivos), si falta `exec`, si el core no esta inicializado o si no hay memoria
 * (ver bgc_last_error). NO ejecuta la instancia: para la ejecucion sincrona de BGD2 llamar despues a
 * bgc_instance_exec(). */
BGC_API bgc_instance *bgc_instance_create(const bgc_instance_desc *desc);
/* Es lo esperado: crear NO ejecuta (asi se pueden rellenar los datos de la instancia antes de su primer frame). Si se quiere
 * la ejecucion inmediata de BGD ("llamar a un proceso lo ejecuta hasta su primer FRAME"), llamar despues a bgc_instance_exec(). */

/* Destruye la instancia y reengancha la jerarquia. Seguro durante una pasada del dispatcher, incluida la
 * instancia en ejecucion. El puntero queda invalido. */
BGC_API void bgc_instance_destroy(bgc_instance *obj);

/* Ejecuta la instancia ahora, de forma sincrona y reentrante (equivale a instance_go). No pasa por
 * on_pre_exec; aplica lo que devuelva el callback igual que el dispatcher. Devuelve 0, o -1 si obj es NULL. */
BGC_API int bgc_instance_exec(bgc_instance *obj);

/* bgc_instance_create + bgc_instance_exec en una llamada (como llamar a un proceso en BGD: se ejecuta ya, hasta su primer frame).
 * Devuelve el ID de la instancia, o -1 si falla la creacion (el motivo, en bgc_last_error). El ID es valido aunque la instancia
 * termine en esa primera ejecucion: bgc_instance_get(id) devuelve NULL si ya no existe. Se devuelve el id y no el puntero porque
 * el puntero puede quedar invalido durante la ejecucion. */
BGC_API int64_t bgc_instance_spawn(const bgc_instance_desc *desc);

/* Recoloca la instancia en su cubo de prioridad ya (equivale a instance_dirty). Normalmente no hace falta:
 * un cambio de h->priority se aplica solo al completarse el frame. */
BGC_API void bgc_instance_reprioritize(bgc_instance *obj);

/* ---- consulta -------------------------------------------------------------------------- */

BGC_API bgc_instance *bgc_instance_get(int64_t id);            /* NULL si el id no existe o esta fuera de rango */
BGC_API int         bgc_instance_exists(const bgc_instance *obj); /* 1 si el puntero es una instancia viva */
BGC_API size_t      bgc_instance_count(void);

BGC_API bgc_instance *bgc_instance_father(const bgc_instance *obj);
BGC_API bgc_instance *bgc_instance_son(const bgc_instance *obj);       /* el hijo mas joven */
BGC_API bgc_instance *bgc_instance_bigbro(const bgc_instance *obj);
BGC_API bgc_instance *bgc_instance_smallbro(const bgc_instance *obj);

/* Recorrido de todas las instancias, de la mas nueva a la mas antigua. Es seguro destruir `obj` al procesarlo
 * si antes se guardo el siguiente. */
BGC_API bgc_instance *bgc_instance_first(void);
BGC_API bgc_instance *bgc_instance_next(const bgc_instance *obj);

/*
 * GET_ID de BGD2: cada llamada devuelve el id de la siguiente instancia viva; 0 cuando no quedan. El recorrido es propio de
 * `me` y se reinicia cada vez que el dispatcher la ejecuta (cada FRAME).
 *   type != 0: instancias de ese tipo, sin incluir a `me`. Tras devolver 0, la siguiente llamada empieza de nuevo.
 *   type == 0: todas, incluida `me`. Tras devolver 0 sigue devolviendo 0 hasta el siguiente FRAME.
 * Si la instancia que tocaba ya no existe, el recorrido termina.
 */
BGC_API int64_t bgc_get_id(bgc_instance *me, int64_t type);
/* EXISTS de BGD2: `target` es un id o un tipo (!= 0); 1 si hay alguna viva (RUNNING, SLEEPING o FROZEN). */
BGC_API int     bgc_exists(int64_t target);

/* Recorrido por tipo (de la mas nueva a la mas antigua). */
BGC_API bgc_instance *bgc_instance_first_by_type(int64_t type);
BGC_API bgc_instance *bgc_instance_next_by_type(const bgc_instance *obj);

/* ---- senales, pausa (port de libmod_misc/m_proc.c; mismos valores que BGD2) -------------- */

#define BGC_ALL_INSTANCES          0       /* como objetivo de bgc_signal: todas menos el llamador */

#define BGC_SIGNAL_KILL          0
#define BGC_SIGNAL_WAKEUP        1
#define BGC_SIGNAL_SLEEP         2
#define BGC_SIGNAL_FREEZE        3
#define BGC_SIGNAL_FORCE         50      /* se suma: ignora signal_mask */
#define BGC_SIGNAL_TREE          100     /* se suma: propaga a los hijos, recursivamente */

#define BGC_SIGNAL_DFL           0       /* acciones de bgc_signal_action */
#define BGC_SIGNAL_IGN           1

#define BGC_SMASK_KILL           0x0001
#define BGC_SMASK_WAKEUP         0x0002
#define BGC_SMASK_SLEEP          0x0004
#define BGC_SMASK_FREEZE         0x0008
#define BGC_SMASK_KILL_TREE      0x0100
#define BGC_SMASK_WAKEUP_TREE    0x0200
#define BGC_SMASK_SLEEP_TREE     0x0400
#define BGC_SMASK_FREEZE_TREE    0x0800

/* 1 si status tiene RUNNING, SLEEPING o FROZEN (el "exists"/"get_id" de BGD). */
BGC_API int bgc_instance_is_alive(const bgc_instance *obj);

/* Envia una senal. `target`: BGC_ALL_INSTANCES (todos menos `caller`), un tipo (< BGC_FIRST_INSTANCE_ID) o un id.
 * `sig`: BGC_SIGNAL_{KILL,WAKEUP,SLEEP,FREEZE} [+ BGC_SIGNAL_FORCE] [+ BGC_SIGNAL_TREE].
 * Devuelve lo mismo que SIGNAL() de BGD2: 0 para todos/tipo, 1 para un id (exista o no, sea valida o no).
 * Rarezas de BGD2 conservadas: KILL sin TREE sobreescribe status (pierde PAUSED/WAITING); el resto conserva
 * WAITING y PAUSED; una instancia que ignora una senal TREE igualmente la propaga a sus hijos; solo se actua sobre
 * instancias vivas (RUNNING/SLEEPING/FROZEN). */
BGC_API int64_t bgc_signal(int64_t target, int64_t sig, const bgc_instance *caller);

/* Fija ignorar/por defecto (BGC_SIGNAL_IGN / DFL) para una senal base (sin FORCE; con o sin TREE). Devuelve 1. */
BGC_API int64_t bgc_signal_action(bgc_instance *obj, int64_t sig, int64_t action);
/* Igual, sobre BGC_ALL_INSTANCES (todos, incluido el llamador), un tipo o un id. Devuelve 0 / 0 / 1. */
BGC_API int64_t bgc_signal_action_target(int64_t target, int64_t sig, int64_t action);

/* LET_ME_ALONE: mata a todas las demas instancias que no esten DEAD (conservando WAITING) y deja a `me` en RUNNING
 * si estaba vivo. */
BGC_API void bgc_let_me_alone(bgc_instance *me);

/* PAUSE()/RESUME(): marcan/desmarcan PAUSED_MASK en todos (pause: menos `except`) y fijan bgc_system_paused(). */
BGC_API void bgc_pause_all(const bgc_instance *except);
BGC_API void bgc_resume_all(void);
BGC_API int  bgc_system_paused(void);

/* ---- dispatcher ------------------------------------------------------------------------ */

typedef void (*bgc_hook_fn)(void *userdata);

/* Hooks de frame: se ejecutan cuando se completa un frame, por prioridad DESCENDENTE (a igual prioridad,
 * en orden de registro). Los sistemas del core (eventos, espera, dibujo...) se registran asi. */
BGC_API int  bgc_frame_hook_add(int64_t priority, bgc_hook_fn fn, void *userdata);
BGC_API void bgc_frame_hook_remove(bgc_hook_fn fn, void *userdata);
/* Ejecuta los hooks de frame ahora. Reentrante (el depurador de BGD2 lo usa desde dentro de exec). */
BGC_API void bgc_run_frame_hooks(void);

/* Ejecuta el bucle principal hasta que no queden instancias o se llame a bgc_quit. Devuelve el codigo de
 * salida. Ver docs/bgd3/EXEC_CONTRACT.md para el algoritmo exacto. */
BGC_API int64_t bgc_run(void);

BGC_API void    bgc_quit(int64_t exit_code);
BGC_API int     bgc_quit_requested(void);
BGC_API int     bgc_frame_completed(void);   /* 1 mientras se ejecutan los hooks del frame completado */

typedef struct bgc_stats {
    int64_t passes;   /* pasadas del dispatcher */
    int64_t execs;    /* llamadas a exec hechas por el dispatcher */
    int64_t frames;   /* frames completados */
} bgc_stats;

BGC_API void bgc_get_stats(bgc_stats *out);

BGC_END_DECLS

#endif

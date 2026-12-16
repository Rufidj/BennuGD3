/*
 * libbgdcore - tests de objetos y dispatcher (contrato: docs/bgd3/EXEC_CONTRACT.md)
 *
 * test_trace es la prueba de regresion principal: reproduce el escenario data/trace/trace.prg, que se
 * ejecuto en BGD2 real, y exige una traza IDENTICA linea a linea a data/trace/trace_bgd2.expected.
 *
 * Uso: test_instance <ruta a trace_bgd2.expected>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <bgdcore/bgdcore.h>

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define S_RUN   BGC_STATUS_RUNNING

static void start(void) { if (bgc_init(NULL) != 0) { printf("bgc_init: %s\n", bgc_last_error()); exit(2); } }
static void stop(void)  { bgc_shutdown(); }

static bgc_instance *mk(int64_t type, bgc_instance *father, bgc_instance_fn exec) {
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = type; d.father = father; d.exec = exec; d.flags |= BGC_INSTANCE_MANUAL_EXIT;
    return bgc_instance_create(&d);
}
static int nop(bgc_instance *o) { (void)o; return 0; }

/* ======================= 1. traza identica a BGD2 ======================= */
static char out[8192]; static int outn;
static int64_t f_label;
static void say(const char *fmt, ...) {
    outn += snprintf(out + outn, sizeof out - outn, "f=%lld ", (long long)f_label);
    va_list ap; va_start(ap, fmt); outn += vsnprintf(out + outn, sizeof out - outn, fmt, ap); va_end(ap);
    out[outn++] = '\n'; out[outn] = 0;
}

typedef struct { int step; int n; } pstate;
enum { T_MAIN = 1, T_A, T_B, T_C, T_D, T_E };

static void frame(bgc_instance *o, int pct) { o->h->frame_percent += pct; }
static void on_destroy_free(bgc_instance *o) { free(o->user); }
static void end_proc(bgc_instance *o) { o->h->status = BGC_STATUS_KILLED; bgc_instance_destroy(o); } /* END de BGD2 */

static int exec_D(bgc_instance *o); static int exec_A(bgc_instance *o); static int exec_B(bgc_instance *o);
static int exec_C(bgc_instance *o); static int exec_E(bgc_instance *o); static int exec_main(bgc_instance *o);

static bgc_instance *spawn(int64_t type, bgc_instance *father, bgc_instance_fn fn) {
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = type; d.father = father; d.exec = fn; d.flags |= BGC_INSTANCE_MANUAL_EXIT; d.user = calloc(1, sizeof(pstate)); d.on_destroy = on_destroy_free;
    bgc_instance *o = bgc_instance_create(&d);
    bgc_instance_exec(o);                  /* llamada a proceso: ejecucion sincrona hasta su 1er FRAME */
    return o;
}

static int64_t idc;
#define KILLED_CHECK(o) if ((o)->h->status & BGC_STATUS_KILLED) { bgc_instance_destroy(o); return 0; }

static int exec_D(bgc_instance *o) { pstate *s = o->user; KILLED_CHECK(o)
    switch (s->step++) { case 0: say("D.1"); frame(o,100); break; default: say("D.2"); end_proc(o); }
    return 0;
}
static int exec_A(bgc_instance *o) { pstate *s = o->user; KILLED_CHECK(o)
    switch (s->step++) {
    case 0: say("A.1"); o->h->priority = 5; frame(o,100); break;
    case 1: say("A.2"); spawn(T_D, o, exec_D); frame(o,100); break;
    case 2: say("A.3"); frame(o,100); break;
    default: say("A.4"); end_proc(o); }
    return 0;
}
static int exec_B(bgc_instance *o) { pstate *s = o->user; KILLED_CHECK(o)
    switch (s->step++) {
    case 0: say("B.1"); frame(o,100); break;
    case 1: say("B.2");
            { bgc_instance *c = bgc_instance_get(idc);
              if (c) c->h->status = (c->h->status & BGC_STATUS_WAITING_MASK) | BGC_STATUS_KILLED; }
            frame(o,100); break;
    case 2: say("B.3"); frame(o,100); break;
    default: say("B.4"); end_proc(o); }
    return 0;
}
static int exec_C(bgc_instance *o) { pstate *s = o->user; KILLED_CHECK(o)
    switch (s->step++) {
    case 0: say("C.1"); frame(o,100); break;
    case 1: say("C.2"); frame(o,100); break;
    case 2: say("C.3"); frame(o,100); break;
    default: say("C.4"); end_proc(o); }
    return 0;
}
static int exec_E(bgc_instance *o) { pstate *s = o->user; KILLED_CHECK(o)
    say("E.%d", ++s->n); frame(o, 50);
    return 0;
}
static int exec_main(bgc_instance *o) { pstate *s = o->user; KILLED_CHECK(o)
    if (s->step++ == 0) {
        say("main.1");
        spawn(T_A, o, exec_A); spawn(T_B, o, exec_B);
        idc = spawn(T_C, o, exec_C)->h->id;
        spawn(T_E, o, exec_E);
        frame(o, 100);
    } else {
        f_label++; say("main.loop");
        if (f_label == 4) { bgc_quit(0); return 0; }
        frame(o, 100);
    }
    return 0;
}

static void test_trace(const char *expected_path) {
    start(); outn = 0; out[0] = 0; f_label = 0;
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = T_MAIN; d.exec = exec_main; d.flags |= BGC_INSTANCE_MANUAL_EXIT; d.user = calloc(1, sizeof(pstate)); d.on_destroy = on_destroy_free;
    bgc_instance_create(&d);
    int64_t rc = bgc_run();
    CHECK(rc == 0, "bgc_run devolvio %lld", (long long)rc);
    stop();                                           /* libera los objetos vivos: ASan/LSan lo verifican */

    FILE *fp = fopen(expected_path, "r");
    CHECK(fp, "no se puede abrir %s", expected_path);
    if (!fp) return;
    char exp[8192]; size_t n = fread(exp, 1, sizeof exp - 1, fp); exp[n] = 0; fclose(fp);
    CHECK(strcmp(exp, out) == 0, "traza != BGD2\n--- BGD2 ---\n%s--- bgdcore ---\n%s", exp, out);
    if (strcmp(exp, out) == 0) {
        int lines = 0; for (size_t i = 0; i < n; i++) lines += exp[i] == '\n';
        printf("ok   traza identica a BGD2 (%d lineas)\n", lines);
    }
}

/* ======================= 2. jerarquia ======================= */
static void test_hierarchy(void) {
    start();
    bgc_instance *p = mk(1, NULL, nop), *a = mk(1, p, nop), *b = mk(1, p, nop), *c = mk(1, p, nop);
    CHECK(p->h->son == c->h->id, "son = ultimo hijo creado");
    CHECK(c->h->bigbro == b->h->id && b->h->bigbro == a->h->id && a->h->bigbro == 0, "cadena bigbro");
    CHECK(a->h->smallbro == b->h->id && b->h->smallbro == c->h->id && c->h->smallbro == 0, "cadena smallbro");
    CHECK(a->h->father == p->h->id, "father");
    CHECK(bgc_instance_father(a) == p && bgc_instance_son(p) == c && bgc_instance_bigbro(c) == b && bgc_instance_smallbro(a) == b,
          "getters de jerarquia");
    int64_t aid = a->h->id, cid = c->h->id;
    bgc_instance_destroy(b);
    CHECK(c->h->bigbro == aid && a->h->smallbro == cid, "destruir el del medio reengancha la cadena");
    bgc_instance_destroy(c);
    CHECK(p->h->son == aid, "destruir el mas joven: son pasa al bigbro");
    stop();
    printf("ok   jerarquia\n");
}

/* ======================= 3. orden y prioridad diferida ======================= */
static char order[64]; static int on;
static int rec(bgc_instance *o) { order[on++] = (char)(intptr_t)o->user; o->h->frame_percent += 100; return 0; }
static void hook_quit(void *ud) { (void)ud; bgc_quit(0); }
static void test_order(void) {
    start(); on = 0;
    bgc_instance *x[5];
    for (int i = 0; i < 5; i++) {
        bgc_instance_desc d; memset(&d, 0, sizeof d);
        d.type = 1; d.exec = rec; d.flags |= BGC_INSTANCE_MANUAL_EXIT; d.user = (void *)(intptr_t)('a' + i);
        x[i] = bgc_instance_create(&d);
    }
    x[1]->h->priority = 10; x[3]->h->priority = -5;       /* no cuentan hasta completar un frame */
    bgc_frame_hook_add(100, hook_quit, NULL);
    bgc_run();
    order[on] = 0;
    CHECK(strcmp(order, "edcba") == 0, "frame 0: LIFO en el cubo 0, obtenido '%s'", order);
    CHECK(x[1]->_last_priority == 10 && x[3]->_last_priority == -5, "prioridad aplicada al completar el frame");
    CHECK(x[1]->h->saved_priority == 10, "saved_priority");
    stop();
    printf("ok   orden LIFO y prioridad diferida\n");
}

/* ======================= 4. destruir durante la pasada ======================= */
static bgc_instance *victim; static int visited;
static int killer(bgc_instance *o) { if (victim) { bgc_instance_destroy(victim); victim = NULL; } bgc_instance_destroy(o); return 0; }
static int victim_fn(bgc_instance *o) { visited++; o->h->frame_percent += 100; return 0; }
static void test_destroy_in_pass(void) {
    start(); visited = 0;
    mk(1, NULL, killer);
    victim = mk(1, NULL, victim_fn);
    mk(1, NULL, victim_fn);
    bgc_frame_hook_add(100, hook_quit, NULL);
    bgc_run();            /* LIFO: otro, victim, killer; killer destruye a victim y a si mismo */
    CHECK(bgc_instance_count() == 1, "queda 1 objeto, hay %zu", bgc_instance_count());
    CHECK(visited == 2, "el otro y la victima ejecutaron antes de morir (%d)", visited);
    stop();
    printf("ok   destruccion durante la pasada (propia y ajena)\n");
}

/* ======================= 5. estados ======================= */
static int pre_calls, exec_calls;
static void pre(bgc_instance *o) { (void)o; pre_calls++; }
static int ex(bgc_instance *o) { exec_calls++; o->h->frame_percent += 100; return 0; }
static void test_status(void) {
    const int64_t sts[] = { S_RUN, BGC_STATUS_SLEEPING, BGC_STATUS_FROZEN,
                            S_RUN | BGC_STATUS_PAUSED_MASK, S_RUN | BGC_STATUS_WAITING_MASK,
                            BGC_STATUS_KILLED | BGC_STATUS_WAITING_MASK };
    start(); pre_calls = exec_calls = 0;
    for (size_t i = 0; i < sizeof sts / sizeof sts[0]; i++) {
        bgc_instance_desc d; memset(&d, 0, sizeof d);
        d.type = 1; d.exec = ex; d.flags |= BGC_INSTANCE_MANUAL_EXIT; d.on_pre_exec = pre;
        bgc_instance *o = bgc_instance_create(&d); o->h->status = sts[i];
    }
    bgc_frame_hook_add(100, hook_quit, NULL);
    bgc_run();
    CHECK(exec_calls == 1 && pre_calls == 1, "solo RUNNING exacto ejecuta (exec=%d pre=%d)", exec_calls, pre_calls);
    stop();

    start(); pre_calls = exec_calls = 0;
    const int64_t dk[] = { BGC_STATUS_KILLED, BGC_STATUS_DEAD };
    for (int i = 0; i < 2; i++) {
        bgc_instance_desc d; memset(&d, 0, sizeof d);
        d.type = 1; d.exec = ex; d.flags |= BGC_INSTANCE_MANUAL_EXIT; d.on_pre_exec = pre;
        bgc_instance *o = bgc_instance_create(&d); o->h->status = dk[i];
    }
    bgc_frame_hook_add(100, hook_quit, NULL);
    bgc_run();
    CHECK(exec_calls == 2 && pre_calls == 0, "KILLED y DEAD ejecutan sin on_pre_exec (exec=%d pre=%d)", exec_calls, pre_calls);
    stop();
    printf("ok   estados\n");
}

/* ======================= 6. cabecera externa (cero copia, como locdata de BGD) ======================= */
typedef struct { bgc_header hdr; int64_t other_locals[8]; } fake_locdata;
static void test_external_header(void) {
    start();
    fake_locdata *loc = (fake_locdata *)malloc(sizeof *loc);
    for (int i = 0; i < 8; i++) loc->other_locals[i] = 0x1111 + i;
    memset(&loc->hdr, 0xAA, sizeof loc->hdr);                 /* basura previa: el core debe inicializar los 11 campos */
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = 7; d.exec = nop; d.flags |= BGC_INSTANCE_MANUAL_EXIT; d.header = &loc->hdr;
    bgc_instance *o = bgc_instance_create(&d);
    CHECK(o && o->h == &loc->hdr, "el objeto usa la cabecera externa");
    CHECK(loc->hdr.id == bgc_instance_get(loc->hdr.id)->h->id && loc->hdr.type == 7 && loc->hdr.status == S_RUN &&
          loc->hdr.priority == 0 && loc->hdr.son == 0 && loc->hdr.father == 0 && loc->hdr.frame_percent == 0,
          "cabecera externa inicializada");
    int ok = 1; for (int i = 0; i < 8; i++) ok &= loc->other_locals[i] == 0x1111 + i;
    CHECK(ok, "no se toca nada fuera de los 11 campos de la cabecera");
    bgc_instance *child = mk(7, o, nop);
    CHECK(loc->hdr.son == child->h->id, "la jerarquia se escribe en la memoria externa");
    bgc_instance_destroy(child);
    bgc_instance_destroy(o);
    ok = 1; for (int i = 0; i < 8; i++) ok &= loc->other_locals[i] == 0x1111 + i;
    CHECK(ok, "destroy no toca la memoria externa");
    free(loc);
    stop();
    printf("ok   cabecera externa (cero copia)\n");
}

/* ======================= 7. consulta: get / exists / por tipo / recorrido ======================= */
static void test_query(void) {
    start();
    bgc_instance *a = mk(5, NULL, nop), *b = mk(6, NULL, nop), *c = mk(5, NULL, nop), *d = mk(5 + 65536, NULL, nop);
    CHECK(bgc_instance_get(a->h->id) == a && bgc_instance_get(0) == NULL && bgc_instance_get(5) == NULL, "get");
    CHECK(bgc_instance_exists(a) && !bgc_instance_exists(NULL), "exists vivo");
    CHECK(bgc_instance_count() == 4, "count");
    bgc_instance *t = bgc_instance_first_by_type(5);
    CHECK(t == c, "por tipo: el mas nuevo primero");
    t = bgc_instance_next_by_type(t);
    CHECK(t == a, "por tipo: siguiente");
    CHECK(bgc_instance_next_by_type(t) == NULL, "por tipo: fin (el tipo 5+65536 colisiona en el hash pero no es del tipo 5)");
    CHECK(bgc_instance_first_by_type(5 + 65536) == d && bgc_instance_first_by_type(99) == NULL, "por tipo: colision/inexistente");
    CHECK(bgc_instance_first() == d && bgc_instance_next(d) == c && bgc_instance_next(a) == NULL, "recorrido general");
    bgc_instance_destroy(b);
    CHECK(!bgc_instance_exists(b) && bgc_instance_count() == 3, "tras destroy");
    CHECK(bgc_instance_get(a->h->id) == a, "otros ids intactos");
    int64_t aid = a->h->id;
    stop();
    CHECK(bgc_instance_count() == 0 && bgc_instance_get(aid) == NULL, "tras shutdown no hay objetos");
    printf("ok   consulta\n");
}

/* ======================= 8. ids: rango de BGD2 conservado (65.536 objetos) ======================= */
static void test_id_limit(void) {
    start();
    size_t n = (size_t)(BGC_LAST_INSTANCE_ID - BGC_FIRST_INSTANCE_ID) + 1;
    bgc_instance **v = (bgc_instance **)malloc(n * sizeof *v);
    size_t made = 0;
    for (; made < n; made++) { v[made] = mk(1, NULL, nop); if (!v[made]) break; }
    CHECK(made == n, "se pueden crear exactamente %zu objetos (creados %zu)", n, made);
    CHECK(v[0]->h->id == BGC_FIRST_INSTANCE_ID && v[n - 1]->h->id == BGC_LAST_INSTANCE_ID, "ids dentro del rango");
    CHECK(mk(1, NULL, nop) == NULL && bgc_last_error()[0] != 0, "el objeto 65537 falla con error");
    int64_t freed = v[1000]->h->id;
    bgc_instance_destroy(v[1000]); v[1000] = NULL;
    bgc_instance *again = mk(1, NULL, nop);
    CHECK(again && again->h->id == freed, "el id liberado se reutiliza");
    stop();                                   /* shutdown destruye los 65.536 */
    free(v);
    printf("ok   limite de ids (65.536)\n");
}

/* ======================= 9. init/shutdown y errores ======================= */
static void test_lifecycle(void) {
    CHECK(!bgc_is_initialized(), "no inicializado al principio");
    CHECK(mk(1, NULL, nop) == NULL, "crear sin init falla");
    start();
    CHECK(bgc_is_initialized(), "inicializado");
    CHECK(bgc_init(NULL) == -1, "doble init es error");
    CHECK(mk(1, NULL, NULL) == NULL, "sin exec falla");
    bgc_instance dead; memset(&dead, 0, sizeof dead);
    bgc_instance_desc d; memset(&d, 0, sizeof d); d.exec = nop; d.flags |= BGC_INSTANCE_MANUAL_EXIT; d.father = &dead;
    CHECK(bgc_instance_create(&d) == NULL, "padre que no es un objeto vivo");
    stop();
    start(); CHECK(bgc_instance_count() == 0, "re-init limpio"); stop();
    CHECK(strcmp(bgc_version(), BGC_VERSION_STRING) == 0, "version");
    printf("ok   init/shutdown y errores\n");
}

/* ======================= 10. hooks: orden y reentrancia ======================= */
static char horder[16]; static int hn;
static void h_a(void *ud) { horder[hn++] = 'a'; (void)ud; }
static void h_b(void *ud) { horder[hn++] = 'b'; (void)ud; }
static void h_c(void *ud) { horder[hn++] = 'c'; (void)ud; }
static void test_hooks(void) {
    start(); hn = 0;
    bgc_frame_hook_add(10, h_a, NULL);
    bgc_frame_hook_add(50, h_b, NULL);
    bgc_frame_hook_add(10, h_c, NULL);      /* misma prioridad que h_a: despues, en orden de registro */
    bgc_run_frame_hooks();
    horder[hn] = 0;
    CHECK(strcmp(horder, "bac") == 0, "hooks por prioridad descendente y estables: '%s'", horder);
    bgc_frame_hook_remove(h_b, NULL); hn = 0; bgc_run_frame_hooks(); horder[hn] = 0;
    CHECK(strcmp(horder, "ac") == 0, "remove: '%s'", horder);
    stop();
    printf("ok   hooks de frame\n");
}

/* ======================= bgc_instance_spawn ======================= */
static int spawn_runs;
static int spawn_exec_stay(bgc_instance *o) { (void)o; spawn_runs++; return 0; }
static int spawn_exec_die(bgc_instance *o) { spawn_runs++; o->h->status = BGC_STATUS_KILLED; bgc_instance_destroy(o); return 0; }

static void test_spawn(void) {
    bgc_instance_desc d; int64_t id, id2;
    start();
    memset(&d, 0, sizeof d); d.type = 7; d.exec = spawn_exec_stay; d.flags |= BGC_INSTANCE_MANUAL_EXIT;
    spawn_runs = 0;
    id = bgc_instance_spawn(&d);
    CHECK(id > 0 && spawn_runs == 1, "spawn: crea y ejecuta ya (id=%lld, ejecuciones=%d)", (long long)id, spawn_runs);
    CHECK(bgc_instance_get(id) != NULL, "spawn: la instancia sigue viva");
    d.exec = spawn_exec_die; spawn_runs = 0;
    id2 = bgc_instance_spawn(&d);
    CHECK(id2 > 0 && id2 != id && spawn_runs == 1, "spawn: devuelve el id aunque muera en su primera ejecucion");
    CHECK(bgc_instance_get(id2) == NULL, "spawn: el id de la que murio ya no existe");
    d.exec = NULL;
    CHECK(bgc_instance_spawn(&d) == -1, "spawn: sin exec es un error (-1)");
    CHECK(bgc_instance_spawn(NULL) == -1, "spawn: sin descriptor es un error (-1)");
    stop();
}

int main(int argc, char **argv) {
    test_lifecycle();
    test_trace(argc > 1 ? argv[1] : "data/trace/trace_bgd2.expected");
    test_hierarchy();
    test_order();
    test_destroy_in_pass();
    test_status();
    test_external_header();
    test_query();
    test_id_limit();
    test_hooks();
    test_spawn();
    printf(fails ? "\n%d FALLOS\n" : "\ntodo OK\n", fails);
    return fails != 0;
}

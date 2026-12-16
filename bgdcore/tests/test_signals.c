/*
 * libbgdcore - senales, pausa, let_me_alone y duplicado de objetos.
 *
 * test_bgd2_scenario reproduce data/signals/signals.prg, ejecutado en BGD2 real, y exige la salida IDENTICA a
 * data/signals/signals_bgd2.expected (incluidas las rarezas de BGD2: KILL sin TREE pierde PAUSED, un objeto que
 * ignora una senal TREE la propaga igualmente, valores de retorno 0/1...).
 *
 * Uso: test_signals <ruta a signals_bgd2.expected>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <bgdcore/bgdcore.h>

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static int nop(bgc_instance *o) { (void)o; return 0; }
static bgc_instance *mk(int64_t type, bgc_instance *father) {
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = type; d.father = father; d.exec = nop;
    return bgc_instance_create(&d);
}

/* ============ 1. escenario de BGD2 ============ */
enum { T_MAIN = 1, T_NODE, T_LEAF };
static int64_t ids[10], lf[3];
static char out[16384]; static int outn;

static int64_t status_of(int64_t id) { bgc_instance *o = bgc_instance_get(id); return o ? o->h->status : 0; }
static void dump(const char *label, int64_t ret) {
    outn += snprintf(out + outn, sizeof out - outn, "%s ret=%lld:", label, (long long)ret);
    for (int i = 1; i <= 5; i++) outn += snprintf(out + outn, sizeof out - outn, " %lld", (long long)status_of(ids[i]));
    for (int i = 0; i < 3; i++)  outn += snprintf(out + outn, sizeof out - outn, " %lld", (long long)status_of(lf[i]));
    outn += snprintf(out + outn, sizeof out - outn, "\n");
}
static void sayf(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt); outn += vsnprintf(out + outn, sizeof out - outn, fmt, ap); va_end(ap);
    out[outn++] = '\n'; out[outn] = 0;
}

#define SIG_T(x)   (BGC_SIGNAL_TREE + (x))
#define SIG_F(x)   (BGC_SIGNAL_FORCE + (x))
#define SIG_TF(x)  (BGC_SIGNAL_TREE + BGC_SIGNAL_FORCE + (x))

static void test_bgd2_scenario(const char *expected_path) {
    bgc_init(NULL); outn = 0; out[0] = 0;
    bgc_instance *m = mk(T_MAIN, NULL);
    /* mismo orden de creacion que signals.prg: node(1){ node(2){ node(4) } node(3) } node(5) leaf*3 */
    bgc_instance *n1 = mk(T_NODE, m);  ids[1] = n1->h->id;
    bgc_instance *n2 = mk(T_NODE, n1); ids[2] = n2->h->id;
    bgc_instance *n4 = mk(T_NODE, n2); ids[4] = n4->h->id;
    bgc_instance *n3 = mk(T_NODE, n1); ids[3] = n3->h->id;
    bgc_instance *n5 = mk(T_NODE, m);  ids[5] = n5->h->id;
    for (int k = 0; k < 3; k++) lf[k] = mk(T_LEAF, m)->h->id;
    int64_t r;

    dump("base", 0);
    r = bgc_signal(ids[2], BGC_SIGNAL_FREEZE, m);           dump("freeze n2", r);
    r = bgc_signal(ids[2], BGC_SIGNAL_WAKEUP, m);           dump("wakeup n2", r);
    r = bgc_signal(ids[1], SIG_T(BGC_SIGNAL_SLEEP), m);     dump("sleep_tree n1", r);
    r = bgc_signal(ids[1], BGC_SIGNAL_WAKEUP, m);           dump("wakeup n1 solo", r);
    r = bgc_signal(ids[1], SIG_TF(BGC_SIGNAL_WAKEUP), m);   dump("wakeup_tree_force n1", r);

    bgc_signal_action_target(ids[3], BGC_SIGNAL_SLEEP, BGC_SIGNAL_IGN);
    r = bgc_signal(ids[3], BGC_SIGNAL_SLEEP, m);            dump("sleep n3 ignorado", r);
    r = bgc_signal(ids[3], SIG_F(BGC_SIGNAL_SLEEP), m);     dump("sleep_force n3", r);
    r = bgc_signal(ids[3], BGC_SIGNAL_WAKEUP, m);           dump("wakeup n3 ignorado?", r);
    bgc_signal_action_target(ids[3], BGC_SIGNAL_SLEEP, BGC_SIGNAL_DFL);
    r = bgc_signal(ids[3], BGC_SIGNAL_WAKEUP, m);           dump("wakeup n3", r);

    bgc_signal_action_target(ids[1], SIG_T(BGC_SIGNAL_FREEZE), BGC_SIGNAL_IGN);
    r = bgc_signal(ids[1], SIG_T(BGC_SIGNAL_FREEZE), m);    dump("freeze_tree n1 ignorado", r);
    r = bgc_signal(ids[1], SIG_TF(BGC_SIGNAL_FREEZE), m);   dump("freeze_tree_force n1", r);
    r = bgc_signal(ids[1], SIG_TF(BGC_SIGNAL_WAKEUP), m);   dump("wakeup_tree_force n1 b", r);
    bgc_signal_action_target(ids[1], SIG_T(BGC_SIGNAL_FREEZE), BGC_SIGNAL_DFL);

    r = bgc_signal(ids[1], 77, m);                          dump("senal invalida", r);
    r = bgc_signal(999999, BGC_SIGNAL_KILL, m);             dump("id inexistente", r);

    r = bgc_signal(T_LEAF, BGC_SIGNAL_FREEZE, m);           dump("freeze type leaf", r);
    r = bgc_signal(T_LEAF, BGC_SIGNAL_WAKEUP, m);           dump("wakeup type leaf", r);

    bgc_pause_all(m);                                       dump("pause", 0);
    r = bgc_signal(ids[2], BGC_SIGNAL_KILL, m);             dump("kill n2 pausado", r);
    r = bgc_signal(ids[3], SIG_T(BGC_SIGNAL_KILL), m);      dump("kill_tree n3 pausado", r);
    bgc_resume_all();                                       dump("resume", 0);
    r = bgc_signal(ids[4], BGC_SIGNAL_KILL, m);             dump("kill n4 (hijo de n2 muerto)", r);
    r = bgc_signal(ids[2], BGC_SIGNAL_WAKEUP, m);           dump("wakeup sobre KILLED", r);

    r = bgc_signal(BGC_ALL_INSTANCES, BGC_SIGNAL_SLEEP, m);   dump("sleep ALL", r);
    sayf("main=%lld", (long long)m->h->status);
    r = bgc_signal(BGC_ALL_INSTANCES, SIG_T(BGC_SIGNAL_WAKEUP), m); dump("wakeup_tree ALL", r);

    bgc_let_me_alone(m);                                    dump("let_me_alone", 0);
    sayf("main=%lld", (long long)m->h->status);
    (void)n3; (void)n4; (void)n5;
    bgc_shutdown();

    FILE *fp = fopen(expected_path, "r");
    CHECK(fp, "no se puede abrir %s", expected_path);
    if (!fp) return;
    char exp[16384]; size_t n = fread(exp, 1, sizeof exp - 1, fp); exp[n] = 0; fclose(fp);
    CHECK(strcmp(exp, out) == 0, "senales != BGD2\n--- BGD2 ---\n%s--- bgdcore ---\n%s", exp, out);
    if (strcmp(exp, out) == 0) {
        int lines = 0; for (size_t i = 0; i < n; i++) lines += exp[i] == '\n';
        printf("ok   senales identicas a BGD2 (%d lineas)\n", lines);
    }
}

/* ============ 2. bits de pausa/espera y system_paused ============ */
static void test_pause_flags(void) {
    bgc_init(NULL);
    bgc_instance *a = mk(1, NULL), *b = mk(1, NULL);
    CHECK(!bgc_system_paused(), "no pausado al inicio");
    b->h->status |= BGC_STATUS_WAITING_MASK;
    bgc_pause_all(a);
    CHECK(bgc_system_paused() && !(a->h->status & BGC_STATUS_PAUSED_MASK) && (b->h->status & BGC_STATUS_PAUSED_MASK),
          "pause excluye al llamador y marca al resto");
    bgc_resume_all();
    CHECK(!bgc_system_paused() && !(b->h->status & BGC_STATUS_PAUSED_MASK) && (b->h->status & BGC_STATUS_WAITING_MASK),
          "resume solo limpia PAUSED");
    CHECK(bgc_instance_is_alive(a) && !bgc_instance_is_alive(NULL), "is_alive");
    a->h->status = BGC_STATUS_KILLED;
    CHECK(!bgc_instance_is_alive(a), "KILLED no esta vivo");
    bgc_shutdown();
    printf("ok   pausa, espera, is_alive\n");
}

/* ============ 3. duplicado (fork): BGC_INSTANCE_INHERIT ============ */
typedef struct { bgc_header hdr; int64_t locals[4]; } locdata;
static void test_duplicate(void) {
    bgc_init(NULL);
    locdata *pl = (locdata *)calloc(1, sizeof *pl);
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = 9; d.exec = nop; d.header = &pl->hdr;
    bgc_instance *p = bgc_instance_create(&d);
    p->h->priority = 7; p->h->frame_percent = 40; p->h->saved_priority = 7; p->h->saved_status = 3;
    bgc_signal_action(p, BGC_SIGNAL_KILL, BGC_SIGNAL_IGN);
    for (int i = 0; i < 4; i++) pl->locals[i] = 100 + i;
    bgc_instance_reprioritize(p);
    bgc_instance *old_son = mk(9, p);

    locdata *cl = (locdata *)malloc(sizeof *cl);
    memcpy(cl, pl, sizeof *cl);                              /* la capa 2 copia los locals del padre */
    memset(&d, 0, sizeof d);
    d.flags = BGC_INSTANCE_INHERIT; d.father = p; d.exec = nop; d.header = &cl->hdr;
    bgc_instance *c = bgc_instance_create(&d);
    CHECK(c != NULL, "fork: %s", bgc_last_error());
    if (c) {
        CHECK(c->h->id != p->h->id && c->h->type == 9, "id nuevo, tipo heredado");
        CHECK(c->h->priority == 7 && c->_last_priority == 7 && c->h->frame_percent == 40 &&
              c->h->saved_priority == 7 && c->h->saved_status == 3, "prioridad y frame_percent heredados");
        CHECK(c->h->status == BGC_STATUS_RUNNING, "status RUNNING");
        CHECK(c->h->father == p->h->id && p->h->son == c->h->id && c->h->bigbro == old_son->h->id &&
              old_son->h->smallbro == c->h->id && c->h->son == 0 && c->h->smallbro == 0,
              "el clon es hijo del original, el mas joven");
        CHECK(c->signal_mask == BGC_SMASK_KILL, "signal_mask heredada");
        CHECK(cl->locals[2] == 102, "los demas locals son los copiados");
        CHECK(bgc_instance_first_by_type(9) == c, "registrado por tipo");
        /* ignora KILL como el original */
        bgc_signal(c->h->id, BGC_SIGNAL_KILL, NULL);
        CHECK(c->h->status == BGC_STATUS_RUNNING, "hereda la mascara de senales");
    }
    memset(&d, 0, sizeof d); d.flags = BGC_INSTANCE_INHERIT; d.exec = nop; d.header = &cl->hdr;
    CHECK(bgc_instance_create(&d) == NULL, "INHERIT sin padre falla");
    memset(&d, 0, sizeof d); d.flags = BGC_INSTANCE_INHERIT; d.exec = nop; d.father = p;
    CHECK(bgc_instance_create(&d) == NULL, "INHERIT sin header falla");
    bgc_shutdown();
    free(pl); free(cl);
    printf("ok   duplicado (BGC_INSTANCE_INHERIT)\n");
}

/* ============ 4. senales sobre objetos destruidos / robustez ============ */
static void test_robustness(void) {
    bgc_init(NULL);
    bgc_instance *a = mk(1, NULL);
    int64_t id = a->h->id;
    bgc_instance_destroy(a);
    CHECK(bgc_signal(id, BGC_SIGNAL_KILL, NULL) == 1, "senal a id destruido: 1");
    CHECK(bgc_signal(BGC_ALL_INSTANCES, BGC_SIGNAL_KILL, NULL) == 0, "ALL sin objetos: 0");
    CHECK(bgc_signal(7, BGC_SIGNAL_KILL, NULL) == 0, "tipo sin objetos: 0");
    bgc_let_me_alone(NULL); bgc_pause_all(NULL); bgc_resume_all();
    CHECK(bgc_signal_action(NULL, BGC_SIGNAL_KILL, BGC_SIGNAL_IGN) == 1, "signal_action(NULL) no revienta");
    bgc_shutdown();
    CHECK(bgc_signal(1, 0, NULL) == 1, "sin init no revienta");
    printf("ok   robustez\n");
}

int main(int argc, char **argv) {
    test_bgd2_scenario(argc > 1 ? argv[1] : "data/signals/signals_bgd2.expected");
    test_pause_flags();
    test_duplicate();
    test_robustness();
    printf(fails ? "\n%d FALLOS\n" : "\ntodo OK\n", fails);
    return fails != 0;
}

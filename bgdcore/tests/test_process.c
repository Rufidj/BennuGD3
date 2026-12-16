/*
 * Contrato de instancia: consumo devuelto, BGC_END, on_exit (con y sin FRAME), muerte por senal, destroy directo,
 * modo manual y las macros BEGIN/FRAME/END de <bgdcore/process.h>. El comportamiento de la muerte sigue al ONEXIT de
 * BGD2.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/process.h>

static int checks, fails;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static char log_[4096];
static int  frame_no;
static void say(const char *s) { size_t n = strlen(log_); snprintf(log_ + n, sizeof log_ - n, "%d:%s ", frame_no, s); }
static void count_frames(void *ud) { (void)ud; if (++frame_no > 40) bgc_quit(99); }

typedef struct { int i, j, mode, calls, exit_i; bgc_instance *target; int64_t seen_status; int seen_alive; } vars;

static bgc_instance *spawn(bgc_instance_fn exec, bgc_instance_fn on_exit, bgc_instance_cb on_destroy, vars *v) {
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = 1; d.exec = exec; d.on_exit = on_exit; d.on_destroy = on_destroy; d.user = v;
    return bgc_instance_create(&d);
}

static void run(void) {
    frame_no = 1; log_[0] = 0;
    bgc_frame_hook_add(0, count_frames, NULL);
    CHECK(bgc_run() == 0);                 /* 99 = no termino: bucle de frames */
    bgc_frame_hook_remove(count_frames, NULL);
}

static void destroyed(bgc_instance *me) { (void)me; say("destroy"); }

/* ---- consumo del frame ---- */
static int consume_half(bgc_instance *me) {
    vars *v = me->user;
    say("h");
    if (++v->calls == 4) return BGC_END;
    return 50;
}
static int consume_zero(bgc_instance *me) {
    vars *v = me->user;
    say("z");
    return ++v->calls < 3 ? 0 : BGC_END;
}

/* ---- macros: FRAME en bucles, en un switch propio y en on_exit ---- */
static int proc_loops(bgc_instance *me) {
    vars *v = me->user;
    v->calls++;                            /* antes de BEGIN: en cada llamada */
    BEGIN(me);
    for (v->i = 0; v->i < 2; v->i++) {
        for (v->j = 0; v->j < 2; v->j++) { say("body"); FRAME(100); }
        switch (v->mode) {
            case 0:  say("case0"); v->mode = 1; FRAME(100); say("after0"); break;
            default: say("def");   v->mode = 0; FRAME(100); say("after1"); break;
        }
    }
    END;
}
static int exit_frames(bgc_instance *me) {
    vars *v = me->user;
    BEGIN(me);
    say("exit-in");
    v->seen_status = me->h->status; v->seen_alive = bgc_instance_is_alive(me);
    for (v->exit_i = 0; v->exit_i < 2; v->exit_i++) { FRAME(100); say("exit-step"); }
    END;
}
static int forever(bgc_instance *me) { (void)me; say("run"); return 100; }
static int exit_once(bgc_instance *me) { (void)me; say("exit"); return BGC_END; }

/* ---- senales ---- */
static int killer(bgc_instance *me) {
    vars *v = me->user;
    BEGIN(me);
    FRAME(100);
    FRAME(100);
    say("kill");
    bgc_signal(v->target->h->id, BGC_SIGNAL_KILL, me);
    FRAME(100);
    bgc_signal(v->target->h->id, BGC_SIGNAL_KILL, me);   /* en on_exit esta DEAD: no le afecta */
    bgc_let_me_alone(me);
    END;
}
static int self_kill(bgc_instance *me) {
    say("self");
    bgc_signal(me->h->id, BGC_SIGNAL_KILL, me);
    say("sigue");
    return 100;                            /* on_exit en esta misma pasada */
}
static int self_destroy(bgc_instance *me) { say("sd"); bgc_instance_destroy(me); return 100; }

static int manual(bgc_instance *me) {
    vars *v = me->user;
    if (me->h->status == BGC_STATUS_KILLED) { say("manual-killed"); return BGC_END; }
    say("manual");
    if (++v->calls == 1) bgc_signal(me->h->id, BGC_SIGNAL_KILL, me);
    return 100;
}

int main(void) {
    vars a, b;
    CHECK(bgc_init(NULL) == 0);

    memset(&a, 0, sizeof a); spawn(consume_half, NULL, destroyed, &a); run();
    CHECK(!strcmp(log_, "1:h 1:h 2:h 2:h 2:destroy "));
    CHECK(bgc_instance_count() == 0);

    memset(&a, 0, sizeof a); spawn(consume_zero, NULL, NULL, &a); run();
    CHECK(!strcmp(log_, "1:z 1:z 1:z "));

    memset(&a, 0, sizeof a); spawn(proc_loops, exit_frames, destroyed, &a); run();
    CHECK(!strcmp(log_, "1:body 2:body 3:case0 4:after0 4:body 5:body 6:def 7:after1 7:exit-in 8:exit-step 9:exit-step 9:destroy "));
    CHECK(a.calls == 7);
    CHECK(a.seen_status == BGC_STATUS_DEAD && a.seen_alive == 0);

    /* matada por otra instancia, con on_exit de varios frames; nuevas senales y let_me_alone no la cortan */
    memset(&a, 0, sizeof a); memset(&b, 0, sizeof b);
    b.target = spawn(forever, exit_frames, destroyed, &a);
    spawn(killer, NULL, NULL, &b); run();
    CHECK(strstr(log_, "kill ") && strstr(log_, "exit-in") && strstr(log_, "exit-step 5:exit-step") != NULL);
    CHECK(strstr(log_, "destroy") != NULL && bgc_instance_count() == 0);

    memset(&a, 0, sizeof a); spawn(self_kill, exit_once, destroyed, &a); run();
    CHECK(!strcmp(log_, "1:self 1:sigue 1:exit 1:destroy "));

    memset(&a, 0, sizeof a); spawn(self_destroy, exit_once, destroyed, &a); run();
    CHECK(!strcmp(log_, "1:sd 1:destroy "));            /* destroy directo: sin on_exit */

    memset(&a, 0, sizeof a); spawn(self_kill, NULL, destroyed, &a); run();
    CHECK(!strcmp(log_, "1:self 1:sigue 1:destroy "));  /* sin on_exit */

    {   /* modo manual: exec recibe la instancia KILLED y no se usa on_exit */
        bgc_instance_desc d; memset(&d, 0, sizeof d); memset(&a, 0, sizeof a);
        d.flags = BGC_INSTANCE_MANUAL_EXIT; d.type = 1; d.exec = manual; d.on_exit = exit_once; d.on_destroy = destroyed; d.user = &a;
        bgc_instance_create(&d); run();
        CHECK(!strcmp(log_, "1:manual 2:manual-killed 2:destroy "));
    }

    {   /* ejecucion sincrona: misma contabilidad; shutdown no llama a on_exit */
        memset(&a, 0, sizeof a); log_[0] = 0; frame_no = 0;
        bgc_instance *o = spawn(forever, exit_once, destroyed, &a);
        CHECK(bgc_instance_exec(o) == 0 && o->h->frame_percent == 100);
        bgc_shutdown();
        CHECK(!strcmp(log_, "0:run 0:destroy "));
    }

    printf("%s (%d comprobaciones)\n", fails ? "FALLOS" : "todo OK", checks);
    if (fails) printf("log: %s\n", log_);
    return fails != 0;
}

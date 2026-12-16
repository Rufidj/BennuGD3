/* bgc_get_id / bgc_exists: reproduce data/getid/getid.prg y compara con la salida del BGD2 real (expected.txt). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/bgdcore.h>

enum { T_MAIN = 0, T_A = 1, T_B = 2 };        /* en BGD el tipo de main es 0: get_id(type main) == get_id(0) */
static int64_t ids[9];
static int     n, step_;
static char    out[4096];

static int idx(int64_t who) {
    if (who == 0) return 0;
    for (int i = 1; i <= n; i++) if (ids[i] == who) return i;
    return -1;
}
static void emit(const char *s) { strcat(out, s); strcat(out, "\n"); }
static void scan(bgc_instance *me, const char *label, int64_t type, int times) {
    char s[256]; size_t len = (size_t)snprintf(s, sizeof s, "%s", label);
    for (int i = 0; i < times; i++) len += (size_t)snprintf(s + len, sizeof s - len, " %d", idx(bgc_get_id(me, type)));
    emit(s);
}

static int loop_exec(bgc_instance *me) { (void)me; return 100; }

static int main_exec(bgc_instance *me) {
    char s[256];
    switch (step_++) {
        case 0: return 100;
        case 1:
            scan(me, "tipoA", T_A, 9);
            scan(me, "tipoB", T_B, 4);
            scan(me, "todos", 0, 9);
            {   /* BGD2 evalua de izquierda a derecha; en C el orden de los argumentos no esta definido */
                int x = idx(bgc_get_id(me, T_A)), y = idx(bgc_get_id(me, T_B)), z = idx(bgc_get_id(me, T_A));
                snprintf(s, sizeof s, "mezcla %d %d %d", x, y, z);
            }
            emit(s);
            bgc_signal(ids[4], BGC_SIGNAL_SLEEP, me);
            bgc_signal(ids[2], BGC_SIGNAL_KILL, me);
            scan(me, "senales", T_A, 5);
            return 100;
        case 2:
            scan(me, "frame2", T_A, 4);
            scan(me, "todos2", 0, 7);
            scan(me, "propio", T_MAIN, 2);
            snprintf(s, sizeof s, "exists %d %d %d %d %d %d %d %d", bgc_exists(0), bgc_exists(ids[2]), bgc_exists(ids[3]),
                     bgc_exists(ids[4]), bgc_exists(T_A), bgc_exists(T_B), bgc_exists(T_MAIN), bgc_exists(me->h->id));
            emit(s);
            bgc_get_id(me, T_A);                     /* recorrido a medias: el FRAME lo reinicia */
            return 100;
        case 3:
            snprintf(s, sizeof s, "tras_frame_tipo %d", idx(bgc_get_id(me, T_A))); emit(s);
            bgc_get_id(me, 0); bgc_get_id(me, 0);
            return 100;
        case 4:
            snprintf(s, sizeof s, "tras_frame_todos %d", idx(bgc_get_id(me, 0))); emit(s);
            bgc_let_me_alone(me);
            return 100;
        default: {
            int e = bgc_exists(T_A), b = idx(bgc_get_id(me, T_B)), x = idx(bgc_get_id(me, 0)), y = idx(bgc_get_id(me, 0));
            snprintf(s, sizeof s, "solo %d %d %d %d", e, b, x, y);
            emit(s);
            bgc_quit(0);
            return 100;
        }
    }
}

static bgc_instance *spawn(int64_t type, bgc_instance_fn fn, bgc_instance *father) {
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = type; d.exec = fn; d.father = father;
    bgc_instance *o = bgc_instance_create(&d);
    ids[++n] = o->h->id;
    return o;
}

int main(int argc, char **argv) {
    static const int order[] = { T_A, T_B, T_A, T_A, T_B };
    char expected[4096]; size_t len;
    FILE *f;
    if (bgc_init(NULL) != 0) return 1;
    bgc_instance *m = spawn(T_MAIN, main_exec, NULL);
    for (int i = 0; i < 5; i++) spawn(order[i], loop_exec, m);
    bgc_run();
    bgc_shutdown();

    f = fopen(argc > 1 ? argv[1] : "expected.txt", "rb");
    if (!f) { perror("expected.txt"); return 1; }
    len = fread(expected, 1, sizeof expected - 1, f); expected[len] = 0; fclose(f);
    if (strcmp(out, expected)) { printf("FALLA\n--- core:\n%s--- BGD2:\n%s", out, expected); return 1; }
    printf("todo OK\n");
    return 0;
}

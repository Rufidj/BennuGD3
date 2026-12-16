/*
 * libbgdcore - example 1: virtual processes in plain C (no DCB, no interpreter, no graphics).
 *
 * A "process" is an object with an exec callback. Each exec advances to its next "frame"
 * (frame_percent += 100). The dispatcher runs them by priority, like BGD2.
 */
#include <stdio.h>
#include <stdlib.h>
#include <bgdcore/bgdcore.h>

typedef struct { int step; const char *name; } worker;

static int worker_exec(bgc_instance *o) {
    worker *w = (worker *)o->user;
    printf("  [%s] id=%lld priority=%lld step %d\n", w->name, (long long)o->h->id, (long long)o->h->priority, ++w->step);
    if (w->step >= 3) { bgc_instance_destroy(o); return 0; }   /* end of the process */
    return 100;
}
static void worker_free(bgc_instance *o) { free(o->user); }

static bgc_instance *spawn(const char *name, int64_t priority, bgc_instance *father) {
    worker *w = (worker *)calloc(1, sizeof *w); w->name = name;
    bgc_instance_desc d = {0};
    d.type = 1; d.father = father; d.user = w; d.exec = worker_exec; d.on_destroy = worker_free;
    bgc_instance *o = bgc_instance_create(&d);
    o->h->priority = priority;                              /* applied when the first frame completes */
    return o;
}

static int frames_left = 4;
static void on_frame(void *ud) {
    printf("-- complete frame (live objects: %zu)\n", bgc_instance_count());
    if (--frames_left == 0) bgc_quit(0);
}

int main(void) {
    printf("libbgdcore %s\n", bgc_version());
    if (bgc_init(NULL) != 0) { fprintf(stderr, "%s\n", bgc_last_error()); return 1; }
    bgc_frame_hook_add(9000, on_frame, NULL);

    bgc_instance *boss = spawn("boss", 0, NULL);
    spawn("worker-A", 5, boss);
    spawn("worker-B", 0, boss);

    int64_t rc = bgc_run();
    bgc_shutdown();
    return (int)rc;
}

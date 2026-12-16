/*
 * libbgdcore - example 2: processes in C with FRAME inside the logic and on_exit.
 */
#include <stdio.h>
#include <stdlib.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/process.h>

typedef struct { int i, j; } counter;

static int counter_exec(bgc_instance *me) {
    counter *c = me->user;               /* whatever survives a FRAME goes here, not in C locals */
    BEGIN(me);
    for (c->i = 1; c->i <= 3; c->i++) {
        for (c->j = 1; c->j <= 2; c->j++) {
            printf("  lap %d step %d\n", c->i, c->j);
            FRAME(100);
        }
    }
    END;                                 /* ends: goes to on_exit */
}

static int counter_exit(bgc_instance *me) {
    BEGIN(me);
    printf("  leaving...\n");
    FRAME(100);                          /* on_exit can also last several frames */
    printf("  bye\n");
    END;                                 /* destroyed */
}

static void counter_destroy(bgc_instance *me) { free(me->user); }

static void on_frame(void *ud) { (void)ud; printf("-- frame\n"); }

int main(void) {
    bgc_instance_desc d = {0};
    if (bgc_init(NULL) != 0) { fprintf(stderr, "%s\n", bgc_last_error()); return 1; }
    bgc_frame_hook_add(0, on_frame, NULL);
    d.type = 1; d.exec = counter_exec; d.on_exit = counter_exit; d.on_destroy = counter_destroy;
    d.user = calloc(1, sizeof(counter));
    bgc_instance_create(&d);
    bgc_run();
    bgc_shutdown();
    return 0;
}

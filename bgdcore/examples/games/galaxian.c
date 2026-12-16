/*
 * Galaxian (bgd-galaxian.prg, by Kim-elet-o) in plain C on libbgdcore: no DCB, no interpreter.
 * Each process of the .prg is an instance with BEGIN/FRAME/END; the "private" state of each process lives in its struct (me->user).
 *
 *   galaxian [--assets <game directory>] [--auto N]
 *     --auto N: plays by itself for N frames and prints a summary (for tests).
 *
 * Keys: left/right cursors, A = fire, ENTER = START, ESC = quit. Gamepad: d-pad/stick, A, START, BACK.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/process.h>

enum { RES_X = 800, RES_Y = 600, FPS = 60, REGION = 1 };
enum { REG_W = RES_Y * 7 / 8, REG_H = RES_Y, REG_X = RES_X / 2 - REG_W / 2 };
enum { N_FILAS = 6, N_COLS = 10, ESC_X = REG_X + 100, ESC_Y = 60, SEP_X = 41, SEP_Y = 31 };
enum { MSG_WAIT = 1, MSG_ATK_DER, MSG_ATK_IZQ, MSG_KAMIKAZE, MSG_BACK };
enum { SENT_DER = 1, SENT_IZQ = 2 };
enum { EST_ESPERA = 1, EST_ATAQUE = 2 };
enum { EXT_DER = 1, EXT_IZQ = 2 };
enum { LIM_DER = REG_X + REG_W - 18, LIM_IZQ = REG_X + 15, NAVE_LIM_DER = REG_X + REG_W - 20, NAVE_LIM_IZQ = REG_X + 19 };
enum { GR_VIDA = 4, GR_NAVE_A = 5, GR_NAVE_B = 6, GR_DISP_NAVE = 7, GR_BANDERIN = 8, GR_BANDERIN10 = 9, GR_MARC1 = 10, GR_MARC2 = 13,
       GR_MARC3 = 16, GR_MARC4 = 19, GR_DISP_MARC = 22, GR_EXP_NAVE = 23, GR_EXP_MARC = 27, GR_CONTEO = 30 };
enum { T_MAIN = 1, T_MARCIANO, T_DISPARO, T_EXPLOSION, T_CONTROL, T_NAVE, T_SCROLL, T_VIDAS, T_NIVEL, T_STARS };
enum { JK_UP, JK_LEFT, JK_DOWN, JK_RIGHT, JK_MENU, JK_SELECT, JK_A, JK_LAST };

static struct {
    int64_t lib, fnt_red, fnt_white;
    int64_t sentido, control, nave, vidas, score, top, nivel;
    int     js[JK_LAST];
    const char *dir;
    int     auto_on, auto_frames, frame_no;
    int     kills, deaths, shots, games;      /* summary */
} G;

/* ---- input ------------------------------------------------------------------------------------------------------------ */

static void jkeys_poll(void) {
    static const int keys[JK_LAST] = { BGC_KEY_UP, BGC_KEY_LEFT, BGC_KEY_DOWN, BGC_KEY_RIGHT, BGC_KEY_ESC, BGC_KEY_ENTER, BGC_KEY_A };
    int i;
    int64_t joy;
    for (i = 0; i < JK_LAST; i++) G.js[i] = bgc_key_pressed(keys[i]) ? 1 : 0;
    joy = bgc_joy_query_specific(-1, BGC_JOY_QUERY_FIRST_ATTACHED, 0);
    if (joy != -1) {
        int64_t lx = bgc_joy_query_specific(joy, BGC_JOY_AXIS_LEFTX, 0);
        G.js[JK_LEFT]   |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_DPAD_LEFT, 0) || lx < -16384;
        G.js[JK_RIGHT]  |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_DPAD_RIGHT, 0) || lx > 16383;
        G.js[JK_MENU]   |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_BACK, 0) != 0;
        G.js[JK_SELECT] |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_START, 0) != 0;
        G.js[JK_A]      |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_A, 0) != 0;
    }
    if (G.auto_on) {
        static int dir, hold;
        G.js[JK_SELECT] = 1;
        G.js[JK_A] = 1;
        if (hold-- <= 0) { dir = (int)bgc_rand_range(0, 2); hold = (int)bgc_rand_range(10, 60); }
        if (dir == 1) G.js[JK_LEFT] = 1; else if (dir == 2) G.js[JK_RIGHT] = 1;
    }
}

/* ---- util ------------------------------------------------------------------------------------------------------------- */

typedef struct {
    double  xi, yi;                         /* position in formation (alien) */
    int     tipo, fase, mem_graph, cont_anim, cont_gen, desviacion, angulo, intervalo, puntos, msg;
    int     estado, cont, linea, flag_muerte, aux, swap, attack[N_FILAS];       /* control */
    int     i, kind;                        /* shot / explosion */
    int64_t disparo;                        /* ship */
    int     mem_vidas, mem_nivel, fase_scroll, cont_scroll;
    bgc_graph *map;
    struct { double x, y; int color, start, counter, status; } star[100];
} ent;

static void ent_free(bgc_instance *o) { free(o->user); }

static bgc_instance *spawn(int64_t type, bgc_instance_fn exec, bgc_instance_fn on_exit, int64_t file, int64_t graph, double x, double y) {
    ent *e = calloc(1, sizeof *e);
    bgc_instance_desc d;
    bgc_instance *o;
    if (!e) return NULL;
    memset(&d, 0, sizeof d);
    d.type = type; d.exec = exec; d.on_exit = on_exit; d.on_destroy = ent_free; d.user = e;
    o = bgc_gfx_instance_create(&d, file, graph, x, y);
    if (!o) { free(e); return NULL; }
    return o;
}

static bgc_instance *spawn_game(int64_t type, bgc_instance_fn exec, bgc_instance_fn on_exit, int64_t graph, double x, double y, int circle) {
    bgc_instance *o = spawn(type, exec, on_exit, G.lib, graph, x, y);
    if (!o) return NULL;
    bgc_gfx_instance_render(o)->region = REGION;
    if (circle && o->collider) ((bgc_collider *)o->collider)->shape = BGC_SHAPE_CIRCLE;
    return o;
}

static int region_out(bgc_instance *me, int region) {
    bgc_render *r = bgc_gfx_instance_render(me);
    bgc_graph *g = bgc_gfx_bitmap_get(r->file, r->graph);
    bgc_region bb;
    if (!g) return 0;
    bgc_gfx_instance_get_bbox(me, g, &bb);
    return bgc_gfx_region_is_out(&bgc_gfx_regions[region], &bb);
}

static int64_t text_at(int64_t font, int64_t x, int64_t y, int64_t al, const char *s) { return bgc_gfx_text_new(font, x, y, al, s); }

static void texts_title(void) {
    text_at(G.fnt_white, 400, 200, BGC_ALIGN_TOP, "Galaxian");
    text_at(G.fnt_white, 400, 440, BGC_ALIGN_TOP, "Press ENTER/START to start");
    text_at(G.fnt_white, 400, 480, BGC_ALIGN_TOP, "or ESCAPE/BACK to exit");
    text_at(G.fnt_red, 200, 0, BGC_ALIGN_TOP_LEFT, "1UP          HIGH SCORE");
    bgc_gfx_text_new_var(G.fnt_white, 235, 22, BGC_ALIGN_TOP, &G.score, BGC_TEXT_INT);
    bgc_gfx_text_new_var(G.fnt_white, 355, 22, BGC_ALIGN_TOP, &G.top, BGC_TEXT_INT);
}

static void blit_to(bgc_graph *dest, int64_t graph, double x, double y) {
    bgc_graph *g = bgc_gfx_bitmap_get(G.lib, graph);
    if (!g || !dest) return;
    bgc_gfx_shader_deactivate();
    bgc_gfx_blit(dest, NULL, x, y, 0, 0, 100.0, 100.0, BGC_POINT_UNDEFINED, BGC_POINT_UNDEFINED, g, NULL, 255, 255, 255, 255, BGC_BLEND_DISABLED, NULL);
}

/* ---- shot / explosion --------------------------------------------------------------------------------------------------- */

static int shot_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    int64_t diana;
    BEGIN(me);
    if (e->kind == 1) {                                         /* shot of the ship */
        for (;;) {
            r->graph = GR_DISP_NAVE;
            r->y -= 6;
            diana = bgc_gfx_collision(me, T_MARCIANO);
            if (diana) { bgc_signal(diana, BGC_SIGNAL_KILL, me); G.kills++; break; }
            if (region_out(me, REGION)) break;
            FRAME(100);
        }
    } else {                                                    /* shot of an alien */
        for (;;) {
            r->graph = GR_DISP_MARC;
            r->y += 5;
            diana = bgc_gfx_collision(me, T_NAVE);
            if (diana) { bgc_signal(diana, BGC_SIGNAL_KILL, me); break; }
            if (region_out(me, REGION)) break;
            FRAME(100);
        }
    }
    END;
}

static bgc_instance *shot_new(double x, double y, int kind) {
    bgc_instance *o = spawn_game(T_DISPARO, shot_exec, NULL, 0, x, y, 1);
    if (o) ((ent *)o->user)->kind = kind;
    return o;
}

static int explosion_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    BEGIN(me);
    r->graph = e->kind == 1 ? GR_EXP_NAVE : GR_EXP_MARC;
    for (;;) {
        e->i++;
        if (e->i == 5) {
            e->i = 0;
            r->graph++;
            if (r->graph >= (e->kind == 1 ? GR_EXP_NAVE + 4 : GR_EXP_MARC + 3)) break;
        }
        FRAME(100);
    }
    END;
}

static void explosion_new(double x, double y, int kind) {
    bgc_instance *o = spawn_game(T_EXPLOSION, explosion_exec, NULL, kind == 1 ? GR_EXP_NAVE : GR_EXP_MARC, x, y, 0);
    if (o) ((ent *)o->user)->kind = kind;
}

/* ---- alien ------------------------------------------------------------------------------------------------------------ */

static int marciano_exit(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    if (G.vidas >= 0) {
        explosion_new(r->x, r->y, 2);
        G.score += (e->msg == MSG_WAIT) ? e->puntos : e->puntos * 2;
    }
    return BGC_END;
}

static int marciano_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    bgc_instance *nave, *ctl;
    BEGIN(me);
    e->msg = MSG_WAIT;
    e->angulo = 90000;
    switch (e->tipo) {
        case 1: e->mem_graph = GR_MARC1; e->puntos = 20; break;
        case 2: e->mem_graph = GR_MARC2; e->puntos = 30; break;
        case 3: e->mem_graph = GR_MARC3; e->puntos = 50; break;
        default: e->mem_graph = GR_MARC4; e->puntos = 80; break;
    }
    r->graph = e->mem_graph + e->fase;
    for (;;) {
        if (++e->cont_anim == 20) {
            e->cont_anim = 0;
            if (++e->fase == 3) e->fase = 0;
            r->graph = e->mem_graph + e->fase;
        }
        ctl = bgc_instance_get(G.control);
        switch (G.sentido) {
            case SENT_DER:
                e->xi++;
                if (e->xi > LIM_DER && e->msg == MSG_WAIT && ctl) ((ent *)ctl->user)->msg = SENT_IZQ;
                break;
            case SENT_IZQ:
                e->xi--;
                if (e->xi < LIM_IZQ && e->msg == MSG_WAIT && ctl) ((ent *)ctl->user)->msg = SENT_DER;
                break;
        }
        nave = bgc_instance_get(G.nave);
        switch (e->msg) {
            case MSG_WAIT:
                r->x = e->xi;
                break;
            case MSG_ATK_DER:
            case MSG_ATK_IZQ:
                if (e->msg == MSG_ATK_DER) {
                    bgc_gfx_xadvance(me, e->angulo, 3);
                    e->angulo -= 5000;
                    r->angle -= 5000;
                    if (e->angulo < -90000) { e->cont_gen = 30; e->msg = MSG_KAMIKAZE; }
                } else {
                    bgc_gfx_xadvance(me, e->angulo, 3);
                    e->angulo += 5000;
                    r->angle += 5000;
                    if (e->angulo > 270000) { e->cont_gen = 30; e->msg = MSG_KAMIKAZE; }
                }
                r->graph = e->mem_graph;
                break;
            case MSG_KAMIKAZE:
                if (e->cont_gen > 0) {
                    if (nave) e->angulo = (int)bgc_near_angle(e->angulo, bgc_gfx_get_angle(me, nave), 2000);
                    e->cont_gen--;
                    if (e->cont_gen == 0) {
                        e->desviacion = (int)bgc_rand_range(15000 / 2, 15000);
                        if (e->angulo >= 270000) e->angulo += e->desviacion; else e->angulo -= e->desviacion;
                    }
                } else {
                    if (++e->intervalo == 30) {
                        e->intervalo = 0;
                        shot_new(r->x, r->y + 12, 2);
                    }
                }
                if (nave && bgc_gfx_get_distance(me, nave) > 135 && r->y < 530) r->angle = bgc_gfx_get_angle(me, nave) - 90000;
                bgc_gfx_xadvance(me, e->angulo, 4);
                r->graph = e->mem_graph;
                if (region_out(me, REGION)) { e->msg = MSG_BACK; r->y = 0; r->x = e->xi; }
                break;
            case MSG_BACK:
                r->x = e->xi;
                r->y += 2;
                r->graph = e->mem_graph;
                if (e->yi - r->y < 60) {
                    r->angle -= 180000 / (60 / 2);
                    if (fabs(e->yi - r->y) < 2) {
                        r->y = e->yi;
                        e->msg = MSG_WAIT;
                        r->angle = 0;
                        e->angulo = 90000;
                    }
                } else {
                    r->angle = 180000;
                }
                break;
        }
        if (G.nave && bgc_gfx_collision(me, G.nave)) { bgc_signal(G.nave, BGC_SIGNAL_KILL, me); break; }
        FRAME(100);
    }
    END;
}

static void marciano_new(double x, double y, int tipo, int fase) {
    bgc_instance *o = spawn_game(T_MARCIANO, marciano_exec, marciano_exit, 0, x, y, 1);
    ent *e;
    if (!o) return;
    e = o->user;
    e->xi = x; e->yi = y; e->tipo = tipo; e->fase = fase;
}

static void genera_escuadron(void) {
    static const struct { int linea, tipo; } esc[N_FILAS] = { { 0x48, 4 }, { 0xFC, 3 }, { 0x1FE, 2 }, { 0x3FF, 1 }, { 0x3FF, 1 }, { 0x3FF, 1 } };
    int f, c, fase;
    bgc_signal(T_MARCIANO, BGC_SIGNAL_KILL, NULL);
    for (f = 0; f < N_FILAS; f++) {
        fase = 0;
        for (c = 0; c < N_COLS; c++) {
            fase++;
            if (fase == 3) fase = 0;
            if (esc[f].linea & (1 << c)) marciano_new(ESC_X + SEP_X * c, ESC_Y + SEP_Y * f, esc[f].tipo, fase);
        }
    }
}

/* ---- control ----------------------------------------------------------------------------------------------------------- */

static int marcianos_mismo_mensaje(int msg) {
    bgc_instance *m;
    for (m = bgc_instance_first_by_type(T_MARCIANO); m; m = bgc_instance_next_by_type(m)) if (((ent *)m->user)->msg != msg) return 0;
    return 1;
}

static bgc_instance *marciano_con_mensaje(int msg) {
    bgc_instance *m;
    for (m = bgc_instance_first_by_type(T_MARCIANO); m; m = bgc_instance_next_by_type(m)) if (((ent *)m->user)->msg == msg) return m;
    return NULL;
}

static bgc_instance *marciano_extremo(double linea, int extremo) {
    bgc_instance *m, *mem = NULL;
    for (m = bgc_instance_first_by_type(T_MARCIANO); m; m = bgc_instance_next_by_type(m)) {
        bgc_render *r = bgc_gfx_instance_render(m);
        if (r->y == linea && ((ent *)m->user)->msg == MSG_WAIT) {
            if (!mem) mem = m;
            else if (extremo == EXT_DER ? r->x > bgc_gfx_instance_render(mem)->x : r->x < bgc_gfx_instance_render(mem)->x) mem = m;
        }
    }
    return mem;
}

static int nave_exec(bgc_instance *me);
static bgc_instance *nave_new(void);

static int control_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_instance *m;
    int explo;
    BEGIN(me);
    e->msg = 0;
    e->estado = EST_ESPERA;
    e->cont = 60 * 3;
    for (e->linea = 0; e->linea < N_FILAS; e->linea++) e->attack[e->linea] = e->linea;
    for (;;) {
        if (e->msg == SENT_DER || e->msg == SENT_IZQ) { G.sentido = e->msg; e->msg = 0; }

        if (e->estado == EST_ESPERA) {
            if (--e->cont == 0) { e->estado = EST_ATAQUE; e->cont = 30; }
        } else if (e->estado == EST_ATAQUE && !e->flag_muerte) {
            if (--e->cont == 0) {
                e->cont = 30;
                if (bgc_rand_range(1, 100) <= 25 && marciano_con_mensaje(MSG_WAIT)) {
                    for (e->linea = 0; e->linea < N_FILAS; e->linea++) {
                        e->swap = (int)bgc_rand_range(0, N_FILAS - 1);
                        e->aux = e->attack[e->linea];
                        e->attack[e->linea] = e->attack[e->swap];
                        e->attack[e->swap] = e->aux;
                    }
                    m = NULL;
                    for (e->aux = 0; e->aux < N_FILAS && !m; e->aux++) {
                        double linea = ESC_Y + SEP_Y * e->attack[e->aux];
                        if (G.sentido == SENT_IZQ) {
                            m = marciano_extremo(linea, EXT_DER);
                            if (m) ((ent *)m->user)->msg = MSG_ATK_DER;
                        } else {
                            m = marciano_extremo(linea, EXT_IZQ);
                            if (m) ((ent *)m->user)->msg = MSG_ATK_IZQ;
                        }
                    }
                }
            }
        }

        explo = bgc_exists(T_EXPLOSION);
        if (!bgc_exists(G.nave) && explo) e->flag_muerte = 1;
        if (e->flag_muerte && !explo && marcianos_mismo_mensaje(MSG_WAIT)) {
            G.vidas--;
            G.deaths++;
            if (G.vidas < 0) {
                bgc_signal(T_MARCIANO, BGC_SIGNAL_KILL, me);
            } else {
                bgc_instance *n = nave_new();
                G.nave = n ? n->h->id : 0;
                e->flag_muerte = 0;
            }
        }
        if (G.score > G.top) G.top = G.score;

        if (!bgc_exists(T_MARCIANO)) {
            for (e->cont = 60 * 3; e->cont > 0; e->cont--) FRAME(100);
            e->cont = 60 * 2;
            genera_escuadron();
            G.nivel++;
        }
        FRAME(100);
    }
    END;
}

/* ---- ship -------------------------------------------------------------------------------------------------------------- */

static int nave_exit(bgc_instance *me) {
    bgc_render *r = bgc_gfx_instance_render(me);
    if (G.vidas >= 0) explosion_new(r->x, r->y, 1);
    return BGC_END;
}

static int nave_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    BEGIN(me);
    r->x = RES_X / 2; r->y = 530;
    for (;;) {
        if (G.js[JK_RIGHT]) { r->x += 2; if (r->x > NAVE_LIM_DER) r->x -= 2; }
        if (G.js[JK_LEFT])  { r->x -= 2; if (r->x < NAVE_LIM_IZQ) r->x += 2; }
        if (!bgc_exists(e->disparo)) {
            r->graph = GR_NAVE_A;
            if (G.js[JK_A]) {
                bgc_instance *s = shot_new(r->x, r->y - 16, 1);
                e->disparo = s ? s->h->id : 0;
                G.shots++;
                r->graph = GR_NAVE_B;
            }
        }
        FRAME(100);
    }
    END;
}

static bgc_instance *nave_new(void) { return spawn_game(T_NAVE, nave_exec, nave_exit, GR_NAVE_A, RES_X / 2, 530, 0); }

/* ---- scroll, lives, level, stars ----------------------------------------------------------------------------------------------- */

static int scroll_exec(bgc_instance *me) {
    ent *e = me->user;
    BEGIN(me);
    e->fase_scroll = 1;
    bgc_gfx_scroll_start(0, 0, e->map->code, 0, 0, REGION, 2, 0, 0);
    for (;;) {
        if (++e->cont_scroll == 15) {
            e->cont_scroll = 0;
            if (++e->fase_scroll > 3) e->fase_scroll = 1;
            bgc_gfx_scroll_stop(0);
            bgc_gfx_scroll_start(0, 0, e->map->code, 0, 0, REGION, 2, 0, 0);
        }
        bgc_gfx_state.scroll_extra[0].y0 -= 2;
        FRAME(100);
    }
    END;
}

static int vidas_exec(bgc_instance *me) {
    ent *e = me->user;
    BEGIN(me);
    e->mem_vidas = -1;
    for (;;) {
        if (e->mem_vidas != G.vidas) {
            int n, i;
            e->mem_vidas = (int)G.vidas;
            bgc_gfx_clear(e->map);
            n = e->mem_vidas < 5 ? e->mem_vidas : 5;
            for (i = 0; i < n; i++) blit_to(e->map, GR_VIDA, 17 + i * 40, 20);
        }
        FRAME(100);
    }
    END;
}

static int nivel_exec(bgc_instance *me) {
    ent *e = me->user;
    BEGIN(me);
    e->mem_nivel = -1;
    for (;;) {
        if (e->mem_nivel != G.nivel) {
            int res;
            e->mem_nivel = (int)G.nivel;
            bgc_gfx_clear(e->map);
            res = e->mem_nivel % 10;
            if (res) { blit_to(e->map, GR_BANDERIN, 11, 22); blit_to(e->map, GR_CONTEO + res - 1, 53, 21); }
            res = (e->mem_nivel / 10) % 10;
            if (res) { blit_to(e->map, GR_BANDERIN10, 107, 22); blit_to(e->map, GR_CONTEO + res - 1, 163, 21); }
        }
        FRAME(100);
    }
    END;
}

static void star_reset(ent *e, int i, int top) {
    e->star[i].x = (double)bgc_rand_range(0, RES_X);
    e->star[i].y = top ? (double)bgc_rand_range(-20, -1) : (double)bgc_rand_range(0, RES_Y);
    e->star[i].color = (int)(bgc_rand_range(0, 1) | (bgc_rand_range(0, 1) << 1) | (bgc_rand_range(0, 1) << 2));
    e->star[i].status = top ? 0 : (int)bgc_rand_range(0, 1);
    e->star[i].counter = 0;
    e->star[i].start = (int)bgc_rand_range(10, 30);
}

static int stars_exec(bgc_instance *me) {
    ent *e = me->user;
    int i;
    BEGIN(me);
    for (i = 0; i < 100; i++) star_reset(e, i, 0);
    for (;;) {
        bgc_gfx_clear(e->map);
        for (i = 0; i < 100; i++) {
            if (--e->star[i].counter < 0) { e->star[i].status ^= 1; e->star[i].counter = e->star[i].start; }
            if (e->star[i].status) {
                bgc_gfx_drawing_color_r = (e->star[i].color & 1) ? 255 : 0;
                bgc_gfx_drawing_color_g = (e->star[i].color & 2) ? 255 : 0;
                bgc_gfx_drawing_color_b = (e->star[i].color & 4) ? 255 : 0;
                bgc_gfx_drawing_color_a = 255;
                bgc_gfx_draw_rectangle_filled(e->map, NULL, (int64_t)e->star[i].x - 1, (int64_t)e->star[i].y - 1, 3, 3);
            }
            e->star[i].y++;
            if (e->star[i].y > RES_Y) star_reset(e, i, 1);
        }
        FRAME(100);
    }
    END;
}

/* instance shown with its own map (life bar, level, stars, scroll background) */
static bgc_instance *map_instance(int64_t type, bgc_instance_fn exec, int w, int h, double x, double y, int64_t z, int region) {
    bgc_graph *m = bgc_gfx_bitmap_new_syslib(w, h);
    bgc_instance *o;
    if (!m) return NULL;
    o = spawn(type, exec, NULL, 0, m->code, x, y);
    if (!o) return NULL;
    ((ent *)o->user)->map = m;
    bgc_gfx_instance_render(o)->region = region;
    bgc_gfx_instance_render(o)->z = z;
    return o;
}

/* ---- main program --------------------------------------------------------------------------------------------------------- */

static int main_exec(bgc_instance *me) {
    BEGIN(me);
    map_instance(T_STARS, stars_exec, RES_X, RES_Y, RES_X / 2, RES_Y / 2, 100, 0);
    {
        bgc_instance *s = map_instance(T_SCROLL, scroll_exec, REG_W, REG_H, 0, 0, 600, 0);
        if (s) { bgc_gfx_instance_render(s)->graph = 0; bgc_gfx_instance_render(s)->file = 0; }
    }
    texts_title();
    while (!G.js[JK_MENU]) {
        if (G.js[JK_SELECT]) {
            G.games++;
            bgc_gfx_text_destroy(0);
            G.sentido = SENT_DER; G.vidas = 3 - 1; G.score = 0; G.nivel = 1;
            text_at(G.fnt_red, 200, 0, BGC_ALIGN_TOP_LEFT, "1UP          HIGH SCORE");
            bgc_gfx_text_new_var(G.fnt_white, 235, 22, BGC_ALIGN_TOP, &G.score, BGC_TEXT_INT);
            bgc_gfx_text_new_var(G.fnt_white, 355, 22, BGC_ALIGN_TOP, &G.top, BGC_TEXT_INT);
            map_instance(T_VIDAS, vidas_exec, 240, 42, REG_X + 120, 575, 0, REGION);
            map_instance(T_NIVEL, nivel_exec, 188, 45, REG_X + 430, 575, 0, REGION);
            genera_escuadron();
            {
                bgc_instance *c = spawn(T_CONTROL, control_exec, NULL, 0, 0, 0, 0);
                G.control = c ? c->h->id : 0;
                c = nave_new();
                G.nave = c ? c->h->id : 0;
            }
            while (!G.js[JK_MENU] && G.vidas >= 0) FRAME(100);
            G.vidas = -1;
            bgc_gfx_text_destroy(0);
            bgc_signal(T_MARCIANO, BGC_SIGNAL_KILL, me);
            bgc_signal(G.control, BGC_SIGNAL_KILL, me);
            bgc_signal(G.nave, BGC_SIGNAL_KILL, me);
            bgc_signal(T_VIDAS, BGC_SIGNAL_KILL, me);
            bgc_signal(T_NIVEL, BGC_SIGNAL_KILL, me);
            bgc_signal(T_DISPARO, BGC_SIGNAL_KILL, me);
            bgc_signal(T_EXPLOSION, BGC_SIGNAL_KILL, me);
            while (G.js[JK_MENU]) FRAME(100);
            texts_title();
        }
        FRAME(100);
    }
    while (G.js[JK_MENU]) FRAME(100);
    bgc_let_me_alone(me);
    bgc_gfx_text_destroy(0);
    bgc_quit(0);
    END;
}

/* ---- startup ------------------------------------------------------------------------------------------------------------------ */

static const char *asset(const char *name) {
    static char path[1024];
    snprintf(path, sizeof path, "%s/%s", G.dir, name);
    return path;
}

/* Loads the PNGs of gfx/ into a library: the name is <graphic>-<center x>-<center y>-name.png (CargaPngsEnFpg) */
static int64_t load_pngs(void) {
    char pattern[1100], file[1100];
    bgc_dir *d;
    bgc_dir_info *inf;
    int64_t lib = bgc_gfx_grlib_new();
    snprintf(pattern, sizeof pattern, "%s/gfx/*.png", G.dir);
    d = bgc_dir_open(pattern);
    if (!d) return -1;
    while ((inf = bgc_dir_read(d)) != NULL) {
        int code, cx, cy;
        int64_t id;
        bgc_graph *g, *c;
        if (sscanf(inf->filename, "%d-%d-%d-", &code, &cx, &cy) != 3) continue;
        snprintf(file, sizeof file, "%s/gfx/%s", G.dir, inf->filename);
        id = bgc_gfx_load_image(file);
        g = id > 0 ? bgc_gfx_bitmap_get(0, id) : NULL;
        if (!g) continue;
        bgc_gfx_bitmap_set_cpoint(g, 0, cx, cy);
        c = bgc_gfx_bitmap_clone(g);
        if (c) { c->code = code; bgc_gfx_grlib_add_map(lib, c); }
        bgc_gfx_grlib_unload_map(0, id);
    }
    bgc_dir_close(d);
    return lib;
}

static void frame_hook(void *ud) {
    (void)ud;
    jkeys_poll();
    if (bgc_gfx_state.wm_info.exit_status) bgc_quit(0);
    if (G.auto_frames && ++G.frame_no >= G.auto_frames) bgc_quit(0);
}

int main(int argc, char **argv) {
    bgc_config cfg;
    bgc_instance_desc d;
    int i;
    G.dir = ".";
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--assets") && i + 1 < argc) G.dir = argv[++i];
        else if (!strcmp(argv[i], "--auto") && i + 1 < argc) { G.auto_frames = atoi(argv[++i]); G.auto_on = 1; }
    }
    memset(&cfg, 0, sizeof cfg);
    cfg.struct_size = sizeof cfg;
    cfg.flags = BGC_INIT_GFX | BGC_INIT_INPUT | BGC_INIT_AUDIO;
    if (bgc_init(&cfg) != 0) { fprintf(stderr, "bgc_init: %s\n", bgc_last_error()); return 1; }
    bgc_gfx_set_app_title("Galaxian - libbgdcore");
    if (bgc_gfx_set_mode(RES_X, RES_Y, 0) < 0) { fprintf(stderr, "no video\n"); bgc_shutdown(); return 1; }
    bgc_rand_seed((int64_t)time(NULL));

    bgc_gfx_region_define(REGION, REG_X, 0, REG_W, REG_H);
    G.lib = load_pngs();
    G.fnt_red = bgc_gfx_font_load_file(asset("fnt/galaxian.fnt"));
    G.fnt_white = bgc_gfx_font_load_file(asset("fnt/galaxian2.fnt"));
    if (G.lib < 0 || G.fnt_red < 0 || G.fnt_white < 0) {
        fprintf(stderr, "assets not found in '%s' (use --assets <game directory>)\n", G.dir);
        bgc_shutdown();
        return 1;
    }
    bgc_gfx_set_fps(FPS, 3);

    bgc_frame_hook_add(-1000, frame_hook, NULL);
    memset(&d, 0, sizeof d);
    d.type = T_MAIN; d.exec = main_exec;
    bgc_instance_create(&d);
    bgc_run();

    if (G.auto_frames)
        printf("galaxian: frames=%d games=%d score=%lld record=%lld level=%lld shots=%d aliens=%d deaths=%d\n",
               G.frame_no, G.games, (long long)G.score, (long long)G.top, (long long)G.nivel, G.shots, G.kills, G.deaths);
    bgc_shutdown();
    return 0;
}

/*
 * Pac-Man (bgd-pacman.prg, "Classic Pack Games For Bennu") in plain C on libbgdcore: no DCB, no interpreter.
 * Each process of the .prg is an instance with BEGIN/FRAME/END; the "function-processes" (PACMAN_color, camino_fantasma...) are
 * C functions. The screen is composed on a background map (like the original) and the collision map is a graphic of the FPG.
 *
 *   pacman [--assets <game directory>] [--auto N]
 *     --auto N: plays by itself (presses START and moves at random) for N frames and prints a summary (for tests).
 *
 * Keys (same as jkeys.lib): cursors, A = run, ENTER = START, ESC = quit. Gamepad: d-pad/left stick, A, START, BACK.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/process.h>

enum { SCREEN_WIDTH = 640, SCREEN_HEIGHT = 480, FPS_GAME = 30 };
enum { T_MENU = 1, T_PACMAN, T_GHOST, T_EYES, T_LIFE, T_BLINK, T_FRUIT, T_TITLE, T_START, T_END };
enum { JK_UP, JK_LEFT, JK_DOWN, JK_RIGHT, JK_MENU, JK_SELECT, JK_A, JK_LAST };
#define PI_MILI 180000            /* Bennu's pi: thousandths of a degree */

/* ---- game state (the GLOBAL variables of the .prg) ----------------------------------------------------------------- */

static struct {
    int64_t fpg, fnt;
    int64_t snd_inicio, snd_come_fantasma, snd_come_fruta, snd_come_punto, snd_come_puntogr, snd_empieza, snd_muerte;
    int64_t puntuacion_antigua, puntuacion, nivel, puntos, puntuacion_max;
    int64_t vidas[10];
    int     ividas;
    int64_t idpacman;
    bgc_graph *bg;                          /* background.graph: the "screen" */
    const char *dir;
    int     js[JK_LAST];                    /* jkeys_state */
    int     auto_frames, auto_on, frame_no, quit;
    /* summary of --auto mode */
    int     eaten_dots, eaten_ghosts, deaths, fruits;
} G;

/* ---- jkeys: keyboard and gamepad ------------------------------------------------------------------------------------- */

static void jkeys_poll(void) {
    static const int keys[JK_LAST] = { BGC_KEY_UP, BGC_KEY_LEFT, BGC_KEY_DOWN, BGC_KEY_RIGHT, BGC_KEY_ESC, BGC_KEY_ENTER, BGC_KEY_A };
    int i;
    int64_t joy;
    for (i = 0; i < JK_LAST; i++) G.js[i] = bgc_key_pressed(keys[i]) ? 1 : 0;
    joy = bgc_joy_query_specific(-1, BGC_JOY_QUERY_FIRST_ATTACHED, 0);
    if (joy != -1) {
        int64_t lx = bgc_joy_query_specific(joy, BGC_JOY_AXIS_LEFTX, 0), ly = bgc_joy_query_specific(joy, BGC_JOY_AXIS_LEFTY, 0);
        G.js[JK_UP]     |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_DPAD_UP, 0) || ly < -16384;
        G.js[JK_LEFT]   |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_DPAD_LEFT, 0) || lx < -16384;
        G.js[JK_DOWN]   |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_DPAD_DOWN, 0) || ly > 16383;
        G.js[JK_RIGHT]  |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_DPAD_RIGHT, 0) || lx > 16383;
        G.js[JK_MENU]   |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_BACK, 0) != 0;
        G.js[JK_SELECT] |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_START, 0) != 0;
        G.js[JK_A]      |= bgc_joy_query_specific(joy, BGC_JOY_BUTTON_A, 0) != 0;
    }
    if (G.auto_on) {                         /* demo: always START and a random direction every so often */
        static int dir = -1, hold;
        G.js[JK_SELECT] = 1;
        if (hold-- <= 0) { dir = (int)bgc_rand_range(0, 3); hold = (int)bgc_rand_range(5, 40); }
        G.js[dir] = 1;
    }
}

/* ---- util -------------------------------------------------------------------------------------------------------------- */

/* put(): draws on the screen map (map_put with angle, size and flags) */
static void put(int64_t file, int64_t graph, double x, double y, int64_t angle, double size, int64_t flags) {
    bgc_graph *g = bgc_gfx_bitmap_get(file, graph);
    if (!g || !G.bg) return;
    bgc_gfx_shader_deactivate();
    bgc_gfx_blit(G.bg, NULL, x, y, flags, angle, size, size, BGC_POINT_UNDEFINED, BGC_POINT_UNDEFINED, g, NULL, 255, 255, 255, 255, BGC_BLEND_DISABLED, NULL);
}

static int get_index_color(int64_t color) {
    switch (color & 0xffffffffLL) {
        case 0xfcfc54ffLL: return 14;
        case 0x54fc54ffLL: return 10;
        case 0xfc5454ffLL: return 12;
        case 0x5454fcffLL: return 9;
        case 0x54fcfcffLL: return 11;
        case 0xffLL: case 0x0LL: return 16;
    }
    return 0;
}

static int64_t map_get_pixel(int64_t file, int64_t graph, double x, double y) {
    return bgc_gfx_get_pixel(bgc_gfx_bitmap_get(file, graph), (int64_t)x, (int64_t)y);
}

static void play(int64_t snd) { if (snd > 0) bgc_audio_play_sound(snd, 0, -1); }

/* color of the collision map at screen (x, y) (PACMAN_color) */
static int pc_color(double x, double y) {
    if ((x < 105 || x > 534) && (y == 225 || y == 226)) return 12;
    return get_index_color(map_get_pixel(G.fpg, 2, (x - 105) / 2, (y - 1) / 2));
}

static int pc_camino_pacman(double x, double y) {
    int c = pc_color(x, y);
    return c == 10 || c == 12 || c == 14;
}

static int pc_punto(double x, double y) {
    if (get_index_color(map_get_pixel(0, G.bg ? G.bg->code : 0, x, y)) == 16) return 0;
    return pc_color(x, y);
}

static int pc_camino_fantasma(double x, double y, int dir) {
    int n = 0;
    switch (dir) {
        case 0: n = pc_color(x - 2, y); break;
        case 1: n = pc_color(x + 2, y); break;
        case 2: n = pc_color(x, y + 2); break;
        case 3: n = pc_color(x, y - 2); break;
    }
    if (n == 11 && dir == 2 && pc_color(x, y) == 12) n = 0;      /* the ghost does not go back into its house */
    return n == 11 || n == 10 || n == 12 || n == 14;
}

static int pc_cuenta_dir(double x, double y) {
    int c, n = 0;
    for (c = 0; c <= 3; c++) if (pc_camino_fantasma(x, y, c)) n++;
    return n;
}

/* ---- entities ----------------------------------------------------------------------------------------------------------- */

typedef struct {
    int    pc_i;                            /* general counter of the process */
    int    estado, modelo;                  /* ghost: 0 normal, >0 panic counter */
    int    imagen, num_imagenes, dir;
    /* pacman */
    int    velocidad, incr_x, incr_y, paso, grafico_inicial, puntos_por_comido, direccion_pendiente;
    int64_t comido;
    /* menu / start / end */
    int    txt1, txt2, ch_inicio;
    char   text[48];
    /* fruit */
    int    tiempofruta;
    int    txt;                              /* title */
    int64_t last_x;
} ent;

static void ent_free(bgc_instance *o) { free(o->user); }

static bgc_instance *spawn(int64_t type, bgc_instance_fn exec, int64_t graph, double x, double y, int64_t z) {
    ent *e = calloc(1, sizeof *e);
    bgc_instance_desc d;
    bgc_instance *o;
    if (!e) return NULL;
    memset(&d, 0, sizeof d);
    d.type = type; d.exec = exec; d.on_destroy = ent_free; d.user = e;
    o = bgc_gfx_instance_create(&d, G.fpg, graph, x, y);
    if (!o) { free(e); return NULL; }
    bgc_gfx_instance_render(o)->z = z;
    return o;
}

static const int tiempo_capsulas[] = { 0, 300, 240, 180, 140, 120, 100, 80, 60, 40, 0 };
static const int inteligencia[] = { 0, 10, 30, 50, 65, 75, 85, 90, 95, 100, 100 };
static const int pasos[] = { 0, 1, 2, 1 };

static int ghost_exec(bgc_instance *me);
static int eyes_exec(bgc_instance *me);
static int pacman_exec(bgc_instance *me);
static int life_exec(bgc_instance *me);
static int blink_exec(bgc_instance *me);
static int fruit_exec(bgc_instance *me);
static int title_exec(bgc_instance *me);
static int start_exec(bgc_instance *me);
static int end_exec(bgc_instance *me);
static int menu_exec(bgc_instance *me);

static bgc_instance *spawn_ghost(double x, double y, int tipo) {
    bgc_instance *o = spawn(T_GHOST, ghost_exec, 0, x, y, 0);
    if (o) { ((ent *)o->user)->modelo = tipo; ((ent *)o->user)->dir = 3; bgc_gfx_instance_render(o)->region = 1; }
    return o;
}
static void spawn_life(double x) {
    bgc_instance *o = spawn(T_LIFE, life_exec, 4, x, 14, 0);
    if (o && G.ividas < 10) G.vidas[G.ividas] = o->h->id;
}
static void spawn_blink(double x, double y) { spawn(T_BLINK, blink_exec, 0, x, y, 10); }
static void start_game(void) { spawn(T_START, start_exec, 0, 0, 0, 0); }

/* selecciona_dir: returns the direction ghost `g` will take from (x, y) */
static int select_dir(bgc_instance *g, double x, double y, int old_dir) {
    ent *ge = g->user;
    int dir[4], num_dir = 0, c, dir1 = 0, dir2 = 0, r;
    bgc_instance *pac = G.idpacman ? bgc_instance_get(G.idpacman) : NULL;
    bgc_render *gr = bgc_gfx_instance_render(g);

    for (c = 0; c <= 3; c++)
        if (pc_camino_fantasma(x, y, c) && old_dir != (c ^ 1)) dir[num_dir++] = c;
    if (num_dir == 0) dir[num_dir++] = old_dir ^ 1;

    c = dir[bgc_rand_range(0, num_dir - 1)];
    if (bgc_rand_range(0, 100) < inteligencia[G.nivel]) {
        if (ge->estado == 0) {
            if (pac) {
                bgc_render *pr = bgc_gfx_instance_render(pac);
                if (fabs(pr->x - gr->x) > fabs(pr->y - gr->y)) {
                    dir1 = pr->x > gr->x ? 1 : 0;
                    dir2 = pr->y > gr->y ? 2 : 3;
                } else {
                    dir1 = pr->y > gr->y ? 2 : 3;
                    dir2 = pr->x > gr->x ? 1 : 0;
                }
            }
        } else if (pac) {                   /* scared: moves away from pacman */
            bgc_render *pr = bgc_gfx_instance_render(pac);
            if (fabs(pr->x - gr->x) < fabs(pr->y - gr->y)) {
                dir1 = pr->x > gr->x ? 0 : 1;
                dir2 = pr->y > gr->y ? 3 : 2;
            } else {
                dir1 = pr->y > gr->y ? 3 : 2;
                dir2 = pr->x > gr->x ? 0 : 1;
            }
        }
        if (old_dir == dir1 && pc_camino_fantasma(x, y, dir1)) return dir1;
        if (!pc_camino_fantasma(x, y, dir1) && old_dir == dir2 && pc_camino_fantasma(x, y, dir2)) return dir2;
        if (pc_camino_fantasma(x, y, dir1) && old_dir != (dir1 ^ 1)) c = dir1;
        else if (pc_camino_fantasma(x, y, dir2) && old_dir != (dir2 ^ 1)) c = dir2;
    }
    r = c;
    return r;
}

/* ---- ghost --------------------------------------------------------------------------------------------------------------- */

static int ghost_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    BEGIN(me);
    for (;;) {
        e->num_imagenes = (pc_color(r->x, r->y) == 11 || e->estado > 0) ? 1 : 2;

        if (pc_cuenta_dir(r->x, r->y) > 2) {
            e->dir = select_dir(me, r->x, r->y, e->dir);
        } else {
            if (!pc_camino_fantasma(r->x, r->y, e->dir)) e->dir = select_dir(me, r->x, r->y, e->dir);
            if (bgc_rand_range(0, 1000) < 2) e->dir = select_dir(me, r->x, r->y, e->dir ^ 1);
        }
        switch (e->dir) {
            case 0: r->x -= 2; break;
            case 1: r->x += 2; break;
            case 2: r->y += 2; break;
            case 3: r->y -= 2; break;
        }
        if (r->x <= 95) r->x += 450;
        if (r->x >= 546) r->x -= 450;

        if (e->estado == 0) {
            r->graph = e->modelo + e->dir;
        } else {
            if (e->estado < 70) {
                if (e->estado % 7 == 0) r->graph = (r->graph == 11) ? 28 : 11;
            } else {
                r->graph = 11;
            }
            e->estado--;
        }

        if (e->imagen >= e->num_imagenes) { FRAME(100); e->imagen = 0; }
        e->imagen++;
    }
    END;
}

/* ---- eyes ---------------------------------------------------------------------------------------------------------------- */

static int eyes_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    BEGIN(me);
    for (;;) {
        if (r->x < 105) r->x = 105;
        if (r->x > 554) r->x = 554;
        switch (get_index_color(map_get_pixel(G.fpg, 33, (r->x - 105) / 2, (r->y - 1) / 2))) {
            case 14: r->x -= 2; r->graph = 29; break;
            case 10: r->x += 2; r->graph = 30; break;
            case 12: r->y += 2; r->graph = 31; break;
            case 9:  r->y -= 2; r->graph = 32; break;
            case 11: spawn_ghost(r->x, r->y, e->modelo); return BGC_END;      /* gets home: becomes a ghost again */
        }
        if ((e->imagen & 3) == 0) FRAME(100);
        e->imagen++;
    }
    END;
}

/* ---- lives, blinking big dots, fruit, title -------------------------------------------------------------------------------- */

static int life_exec(bgc_instance *me) { (void)me; BEGIN(me); for (;;) FRAME(100); END; }

static int blink_exec(bgc_instance *me) {
    bgc_render *r = bgc_gfx_instance_render(me);
    BEGIN(me);
    for (;;) {
        r->graph = 10;
        FRAME(300);
        r->graph = 0;
        FRAME(300);
    }
    END;
}

static int fruit_exec(bgc_instance *me) {
    static const int g_valor_frutas[] = { 0, 54, 55, 56, 56, 57, 57, 58, 58, 59, 59 };
    static const int g_frutas[] = { 0, 48, 49, 50, 50, 51, 51, 52, 52, 53, 53 };
    static const int valor_frutas[] = { 0, 100, 300, 500, 500, 700, 700, 1000, 1000, 2000, 2000 };
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    BEGIN(me);
    e->tiempofruta = 100;
    r->graph = g_frutas[G.nivel];
    while (e->tiempofruta > 0) {
        e->tiempofruta--;
        if (bgc_gfx_collision(me, T_PACMAN)) {
            play(G.snd_come_fruta);
            G.fruits++;
            e->tiempofruta = -20;
            G.puntuacion += valor_frutas[G.nivel];
            r->graph = g_valor_frutas[G.nivel];
        }
        FRAME(100);
    }
    while (e->tiempofruta < 0) { e->tiempofruta++; FRAME(100); }
    END;
}

static int title_exec(bgc_instance *me) {
    static const int tabla_grafico[] = { 50, 52, 53, 54, 54, 53, 52, 50, 48, 47, 46, 46, 47, 48 };
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    BEGIN(me);
    for (;;) {
        e->pc_i = (e->pc_i + 1) % 14;
        if (e->pc_i == 0) bgc_gfx_text_move(e->txt, 320, 320);
        if (e->pc_i == 7) bgc_gfx_text_move(e->txt, 320, 640);
        r->y = tabla_grafico[e->pc_i];
        FRAME(100);
    }
    END;
}

/* ---- pacman -------------------------------------------------------------------------------------------------------------- */

static void freeze_ghosts(bgc_instance *me) { bgc_signal(T_GHOST, BGC_SIGNAL_FREEZE, me); }
static void wake_ghosts(bgc_instance *me) { bgc_signal(T_GHOST, BGC_SIGNAL_WAKEUP, me); }

static int pacman_exec(bgc_instance *me) {
    ent *e = me->user;
    bgc_render *r = bgc_gfx_instance_render(me);
    bgc_instance *comido;
    BEGIN(me);
    e->velocidad = 2; e->grafico_inicial = 3; e->direccion_pendiente = 1;
    G.idpacman = me->h->id;
    r->region = 1; r->graph = 3; r->x = 320; r->y = 364;

    for (;;) {
        e->velocidad = G.js[JK_A] ? 4 : 2;

        if (G.js[JK_RIGHT] || e->direccion_pendiente == 2) {
            if (pc_camino_pacman(r->x + 2, r->y)) { e->grafico_inicial = 3; r->flags = 0; e->incr_x = 2; e->incr_y = 0; e->direccion_pendiente = 0; }
            else e->direccion_pendiente = 2;
        }
        if (G.js[JK_LEFT] || e->direccion_pendiente == 1) {
            if (pc_camino_pacman(r->x - 2, r->y)) { e->grafico_inicial = 3; r->flags = 1; e->incr_x = -2; e->incr_y = 0; e->direccion_pendiente = 0; }
            else e->direccion_pendiente = 1;
        }
        if (G.js[JK_DOWN] || e->direccion_pendiente == 3) {
            if (pc_camino_pacman(r->x, r->y + 2)) { e->grafico_inicial = 6; r->flags = 0; e->incr_y = 2; e->incr_x = 0; e->direccion_pendiente = 0; }
            else e->direccion_pendiente = 3;
        }
        if (G.js[JK_UP] || e->direccion_pendiente == 4) {
            if (pc_camino_pacman(r->x, r->y - 2)) { e->grafico_inicial = 6; r->flags = 2; e->incr_y = -2; e->incr_x = 0; e->direccion_pendiente = 0; }
            else e->direccion_pendiente = 4;
        }

        if (pc_camino_pacman(r->x + e->incr_x, r->y)) r->x += e->incr_x; else { e->incr_x = 0; e->paso = 1; }
        if (pc_camino_pacman(r->x, r->y + e->incr_y)) r->y += e->incr_y; else { e->incr_y = 0; e->paso = 1; }

        r->graph = e->grafico_inicial + pasos[e->paso];

        e->comido = 0;
        if (e->imagen >= e->velocidad) {
            FRAME(100);
            e->imagen = 0;
            e->comido = bgc_gfx_collision(me, T_GHOST);
            if (e->comido) {
                bgc_instance *g = bgc_instance_get(e->comido);
                bgc_render *gr = g ? bgc_gfx_instance_render(g) : NULL;
                if (!gr || fabs(r->x - gr->x) > 10 || fabs(r->y - gr->y) > 10) e->comido = 0;      /* it is not really close */
            }
            if (e->incr_x != 0 || e->incr_y != 0) e->paso = (e->paso + 1) % 4;
        }
        e->imagen++;

        if (r->x <= 95) r->x += 450;
        if (r->x >= 546) r->x -= 450;

        if (pc_punto(r->x, r->y) == 14) {
            G.puntos++; G.puntuacion += 10; G.eaten_dots++;
            put(G.fpg, 9, r->x, r->y, 0, 100, BGC_B_NOCOLORKEY);       /* erases the dot from the collision map */
            e->imagen++;
            play(G.snd_come_punto);
        }
        if (pc_punto(r->x, r->y) == 10) {
            bgc_instance *g;
            play(G.snd_come_puntogr);
            G.puntos++; G.puntuacion += 50;
            e->puntos_por_comido = 0;
            put(G.fpg, 10, r->x, r->y, 0, 100, BGC_B_NOCOLORKEY);
            for (g = bgc_instance_first_by_type(T_GHOST); g; g = bgc_instance_next_by_type(g)) ((ent *)g->user)->estado = tiempo_capsulas[G.nivel];
        }

        comido = e->comido ? bgc_instance_get(e->comido) : NULL;
        if (comido) {
            ent *ce = comido->user;
            bgc_render *cr = bgc_gfx_instance_render(comido);
            if (ce->estado > 0) {                            /* pacman eats the ghost */
                int64_t graph_viejo;
                play(G.snd_come_fantasma);
                G.eaten_ghosts++;
                freeze_ghosts(me);
                graph_viejo = r->graph;
                r->graph = 0;
                cr->graph = 42 + e->puntos_por_comido;
                e->last_x = graph_viejo;
                FRAME(1500);
                wake_ghosts(me);
                r->graph = e->last_x;
                comido = e->comido ? bgc_instance_get(e->comido) : NULL;       /* in case it no longer exists */
                if (comido) {
                    {
                        bgc_instance *o = spawn(T_EYES, eyes_exec, 0, bgc_gfx_instance_render(comido)->x, bgc_gfx_instance_render(comido)->y, 0);
                        if (o) { ((ent *)o->user)->modelo = ((ent *)comido->user)->modelo; bgc_gfx_instance_render(o)->file = G.fpg; bgc_gfx_instance_render(o)->region = 1; }
                    }
                    bgc_signal(e->comido, BGC_SIGNAL_KILL, me);
                }
                switch (e->puntos_por_comido) {
                    case 0: G.puntuacion += 200; break;
                    case 1: G.puntuacion += 400; break;
                    case 2: G.puntuacion += 800; break;
                    case 3: G.puntuacion += 1600; break;
                    case 4: G.puntuacion += 3200; break;
                }
                e->puntos_por_comido++;
            } else {                                        /* the ghost eats pacman */
                G.deaths++;
                freeze_ghosts(me);
                FRAME(1500);
                bgc_signal(T_GHOST, BGC_SIGNAL_KILL, me);
                bgc_signal(T_EYES, BGC_SIGNAL_KILL, me);
                bgc_signal(T_FRUIT, BGC_SIGNAL_KILL, me);
                r->flags = 0;
                play(G.snd_muerte);
                for (e->pc_i = 34; e->pc_i <= 41; e->pc_i++) { r->graph = e->pc_i; FRAME(400); }
                FRAME(800);
                if (G.ividas != 0) {
                    G.ividas--;
                    bgc_signal(G.vidas[G.ividas], BGC_SIGNAL_KILL, me);
                    start_game();
                } else {
                    spawn(T_END, end_exec, 0, 0, 0, 0);
                }
                return BGC_END;
            }
            e->comido = 0;
        }
    }
    END;
}

/* ---- game start and game over ----------------------------------------------------------------------------------------------- */

static int64_t text_at(int64_t x, int64_t y, const char *s) { return bgc_gfx_text_new(G.fnt, x, y, BGC_ALIGN_TOP, s); }

static void save_max(void) {
    char *base = bgc_path_pref("bennugd.org", "pacman");
    if (base) {
        char path[1024]; FILE *f;
        snprintf(path, sizeof path, "%spacman.dat", base);
        if ((f = fopen(path, "wb"))) { fwrite(&G.puntuacion_max, sizeof G.puntuacion_max, 1, f); fclose(f); }
        free(base);
    }
}

static void reset_game_vars(void) {
    G.puntuacion_antigua = 0; G.puntuacion = 0; G.nivel = 0; G.puntos = 0; G.idpacman = 0;
}

static int start_exec(bgc_instance *me) {
    ent *e = me->user;
    BEGIN(me);
    bgc_audio_stop_sound(-1);
    bgc_gfx_fade_screen_on(200, 0);
    play(G.snd_empieza);
    e->txt1 = (int)text_at(320, 243, "READY!");
    snprintf(e->text, sizeof e->text, "Level %lld", (long long)G.nivel);
    e->txt2 = (int)text_at(320, 152, e->text);
    FRAME(9000);
    bgc_gfx_text_destroy(e->txt1);
    bgc_gfx_text_destroy(e->txt2);
    {
        bgc_instance *o = spawn(T_PACMAN, pacman_exec, 3, 320, 364, 0);
        if (o) { ((ent *)o->user)->velocidad = 2; bgc_gfx_instance_render(o)->region = 1; }
    }
    spawn_ghost(320, 177, 12);
    spawn_ghost(290, 223, 16);
    spawn_ghost(320, 223, 20);
    spawn_ghost(352, 223, 24);
    END;
}

static int end_exec(bgc_instance *me) {
    ent *e = me->user;
    BEGIN(me);
    bgc_let_me_alone(me);
    bgc_gfx_text_destroy(0);
    text_at(320, 197, "GAME OVER");
    FRAME(10000);
    bgc_gfx_fade_screen_off(200, 0);
    bgc_gfx_text_destroy(0);
    if (G.puntuacion > G.puntuacion_max) { G.puntuacion_max = G.puntuacion; save_max(); }
    reset_game_vars();
    (void)e;
    spawn(T_MENU, menu_exec, 0, 0, 0, 0);
    END;
}

/* ---- menu and game loop -------------------------------------------------------------------------------------------------------- */

static void make_lives(void) {
    G.ividas = 0;
    spawn_life((G.ividas * 26) + 552); G.ividas++;
    spawn_life((G.ividas * 26) + 552); G.ividas++;
}

static void blinkers(void) { spawn_blink(128, 56); spawn_blink(512, 56); spawn_blink(128, 364); spawn_blink(512, 364); }

static int menu_exec(bgc_instance *me) {
    ent *e = me->user;
    BEGIN(me);
    blinkers();

    for (;;) {
        e->ch_inicio = bgc_audio_play_sound(G.snd_inicio, 0, -1);
        G.nivel = 1;
        put(G.fpg, 1, 320, 240, 0, 100, 4);
        {
            bgc_instance *t = spawn(T_TITLE, title_exec, 47, 320, 0, -10);
            if (t) ((ent *)t->user)->txt = (int)text_at(320, 320, "Press START");
        }
        text_at(320, 90, "RECORD");
        bgc_gfx_text_new_var(G.fnt, 320, 120, BGC_ALIGN_TOP, &G.puntuacion_max, BGC_TEXT_INT);
        text_at(320, 430, "1996 PACMAN (DIV) - Port TYCO");

        {   /* four decorative transparent ghosts */
            static const double gx[4] = { 320, 290, 320, 352 }, gy[4] = { 177, 223, 223, 223 };
            static const int gt[4] = { 12, 16, 20, 24 };
            int k;
            for (k = 0; k < 4; k++) {
                bgc_instance *g = spawn_ghost(gx[k], gy[k], gt[k]);
                if (g) bgc_gfx_instance_render(g)->flags = 4;
            }
        }
        bgc_gfx_fade_screen_on(200, 0);

        while (!G.js[JK_SELECT]) {
            if (G.js[JK_MENU]) {
                while (G.js[JK_MENU]) FRAME(100);
                bgc_let_me_alone(me);
                bgc_audio_stop_sound(-1);
                G.quit = 1;
                bgc_quit(0);
                return BGC_END;
            }
            FRAME(100);
        }

        bgc_audio_stop_sound(e->ch_inicio);
        bgc_gfx_fade_screen_off(200, 0);
        bgc_let_me_alone(me);
        bgc_gfx_text_destroy(0);
        blinkers();

        put(G.fpg, 1, 320, 240, 0, 100, 0);
        put(G.fpg, 47, 56, 260, PI_MILI / 2, 100, 0);
        put(G.fpg, 47, 585, 260, -PI_MILI / 2, 100, 0);
        bgc_gfx_text_new_var(G.fnt, 100, 0, BGC_ALIGN_TOP_RIGHT, &G.puntuacion, BGC_TEXT_INT);

        make_lives();
        G.puntos = 0;
        G.puntuacion = 0;
        start_game();

        while (G.ividas >= 0 && !G.js[JK_MENU]) {
            if (G.puntos == 246) {                              /* next level */
                G.nivel++;
                if (G.nivel > 10) {
                    bgc_let_me_alone(me);
                    text_at(320, 197, "THE END");
                    text_at(320, 230, "CONGRATULATIONS!");
                    FRAME(10000);
                    bgc_gfx_fade_screen_off(200, 0);
                    bgc_gfx_text_destroy(0);
                    if (G.puntuacion > G.puntuacion_max) { G.puntuacion_max = G.puntuacion; save_max(); }
                    reset_game_vars();
                    spawn(T_MENU, menu_exec, 0, 0, 0, 0);
                    return BGC_END;
                }
                bgc_gfx_fade_screen_off(200, 0);
                bgc_let_me_alone(me);
                make_lives();
                blinkers();
                put(G.fpg, 1, 320, 240, 0, 100, 0);
                G.puntos = 0;
                start_game();
            }
            if (G.puntos == 100 || G.puntos == 200) {
                bgc_instance *f = spawn(T_FRUIT, fruit_exec, 0, 320, 270, 10);
                (void)f;
                G.puntos++;
            }
            if (G.puntuacion >= 10000 && G.puntuacion_antigua < 10000) { spawn_life(G.ividas * 26 + 552); G.ividas++; }
            if (G.puntuacion >= 50000 && G.puntuacion_antigua < 50000) { spawn_life(G.ividas * 26 + 552); G.ividas++; }
            G.puntuacion_antigua = G.puntuacion;
            FRAME(100);
        }
        while (G.js[JK_MENU]) FRAME(100);
        spawn(T_END, end_exec, 0, 0, 0, 0);
        return BGC_END;
    }
    END;
}

/* ---- startup -------------------------------------------------------------------------------------------------------------------- */

static const char *asset(const char *name) {
    static char path[1024];
    snprintf(path, sizeof path, "%s/%s", G.dir, name);
    return path;
}

static void load_max(void) {
    char *base = bgc_path_pref("bennugd.org", "pacman");
    G.puntuacion_max = 10000;
    if (base) {
        char path[1024]; FILE *f;
        snprintf(path, sizeof path, "%spacman.dat", base);
        if ((f = fopen(path, "rb"))) { int64_t v; if (fread(&v, sizeof v, 1, f) == 1) G.puntuacion_max = v; fclose(f); }
        free(base);
    }
}

static void frame_hook(void *ud) {
    (void)ud;
    jkeys_poll();
    if (bgc_gfx_state.wm_info.exit_status) bgc_quit(0);
    if (G.auto_frames && ++G.frame_no >= G.auto_frames) bgc_quit(0);
}

static int main_exec(bgc_instance *me) {
    BEGIN(me);
    FRAME(100);
    spawn(T_MENU, menu_exec, 0, 0, 0, 0);
    END;
}

int main(int argc, char **argv) {
    bgc_config cfg;
    bgc_instance_desc d;
    bgc_graph *blank;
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
    bgc_gfx_set_app_title("Pac-Man - libbgdcore");
    if (bgc_gfx_set_mode(SCREEN_WIDTH, SCREEN_HEIGHT, 0) < 0) { fprintf(stderr, "no video\n"); bgc_shutdown(); return 1; }
    bgc_gfx_set_fps(FPS_GAME, 0);
    bgc_rand_seed((int64_t)time(NULL));

    G.bg = bgc_gfx_bitmap_new_syslib(SCREEN_WIDTH, SCREEN_HEIGHT);           /* "screen emulation" */
    bgc_gfx_state.background.file = 0;
    bgc_gfx_state.background.graph = G.bg ? G.bg->code : 0;

    G.snd_come_fantasma = bgc_audio_load_sound(asset("sfx/comefant.wav"));
    G.snd_come_fruta    = bgc_audio_load_sound(asset("sfx/comefrut.wav"));
    G.snd_come_punto    = bgc_audio_load_sound(asset("sfx/comecoco.wav"));
    G.snd_come_puntogr  = bgc_audio_load_sound(asset("sfx/comegcoc.wav"));
    G.snd_empieza       = bgc_audio_load_sound(asset("sfx/comienzo.wav"));
    G.snd_muerte        = bgc_audio_load_sound(asset("sfx/muerto.wav"));
    G.snd_inicio        = bgc_audio_load_sound(asset("sfx/tambor2.wav"));
    load_max();

    bgc_gfx_region_define(1, 105, 0, SCREEN_WIDTH - 209, SCREEN_HEIGHT);
    G.fpg = bgc_gfx_load_fpg(asset("gfx/pacman.fpg"));
    G.fnt = bgc_gfx_font_load_file(asset("fnt/pacman.fnt"));
    if (G.fpg < 0 || G.fnt < 0) { fprintf(stderr, "assets not found in '%s' (use --assets <game directory>)\n", G.dir); bgc_shutdown(); return 1; }
    blank = bgc_gfx_bitmap_new_syslib(12, 8);
    if (blank) bgc_gfx_font_glyph_set(G.fnt, 32, blank);                     /* glyph_set(fnt, 32, ...): width of the space */

    bgc_frame_hook_add(-1000, frame_hook, NULL);
    memset(&d, 0, sizeof d);
    d.type = T_MENU + 100; d.exec = main_exec;
    bgc_instance_create(&d);

    bgc_run();

    if (G.auto_frames)
        printf("pacman: frames=%d score=%lld level=%lld lives=%d dots=%d ghosts=%d deaths=%d fruits=%d\n",
               G.frame_no, (long long)G.puntuacion, (long long)G.nivel, G.ividas, G.eaten_dots, G.eaten_ghosts, G.deaths, G.fruits);
    bgc_shutdown();
    return 0;
}

/* Mundo bgdcore, parte de colision: mismos objetos, pero como bgc_instance con componente bgc_render. */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/sdl_interop.h>
#include "colworld.h"

#define MAXO 64
static struct { int64_t type, ctype; bgc_render r; bgc_collider col; } spec[MAXO];
static bgc_instance *objs[MAXO];
static int n_objs;
static int noop(bgc_instance *o) { (void)o; return 0; }

void new_col_mouse(int64_t x, int64_t y) {
    bgc_input_state *st = (bgc_input_state *)bgc_input_get_state();      /* el test fija el raton a mano */
    st->mouse.x = x; st->mouse.y = y;
}

void new_col_begin(int n) {
    new_col_free();
    n_objs = n;
    for (int i = 0; i < n; i++) { bgc_render_init(&spec[i].r); bgc_collider_init(&spec[i].col); spec[i].type = 0; }
}

void new_col_set_i(int i, const char *name, int64_t v) {
    bgc_render *r = &spec[i].r;
    if (!strcmp(name, "PROCESS_TYPE")) spec[i].type = v;
    else if (!strcmp(name, "CTYPE")) r->ctype = v;
    else if (!strcmp(name, "CNUMBER")) r->cnumber = v;
    else if (!strcmp(name, "ALPHA")) r->alpha = (uint8_t)v;
    else if (!strcmp(name, "COLORR")) r->color_r = (uint8_t)v;
    else if (!strcmp(name, "COLORG")) r->color_g = (uint8_t)v;
    else if (!strcmp(name, "COLORB")) r->color_b = (uint8_t)v;
    else if (!strcmp(name, "BLEND_MODE")) r->blendmode = v;
    else if (!strcmp(name, "REGIONID")) r->region = v;
    else if (!strcmp(name, "CLIPX")) r->clip.x = v;
    else if (!strcmp(name, "CLIPY")) r->clip.y = v;
    else if (!strcmp(name, "ANGLE")) r->angle = v;
    else if (!strcmp(name, "FLAGS")) r->flags = v;
    else if (!strcmp(name, "CLIPW")) r->clip.w = v;
    else if (!strcmp(name, "CLIPH")) r->clip.h = v;
    else if (!strcmp(name, "GRAPHID")) r->graph = v;
    else if (!strcmp(name, "FILEID")) r->file = v;
    else if (!strcmp(name, "RESOLUTION")) r->resolution = v;
    else if (!strcmp(name, "CSHAPE")) spec[i].col.shape = v;
    else if (!strcmp(name, "CBOX_X")) spec[i].col.cbox_x = v;
    else if (!strcmp(name, "CBOX_Y")) spec[i].col.cbox_y = v;
    else if (!strcmp(name, "CBOX_WIDTH")) spec[i].col.cbox_width = v;
    else if (!strcmp(name, "CBOX_HEIGHT")) spec[i].col.cbox_height = v;
    else { fprintf(stderr, "new_col_set_i: campo desconocido %s\n", name); abort(); }
}

void new_col_set_d(int i, const char *name, double v) {
    bgc_render *r = &spec[i].r;
    if (!strcmp(name, "COORDX")) r->x = v;
    else if (!strcmp(name, "COORDY")) r->y = v;
    else if (!strcmp(name, "COORDZ")) r->z = v;
    else if (!strcmp(name, "GRAPHSIZE")) r->size = v;
    else if (!strcmp(name, "GRAPHSIZEX")) r->size_x = v;
    else if (!strcmp(name, "GRAPHSIZEY")) r->size_y = v;
    else if (!strcmp(name, "GRAPHCENTERX")) r->center.x = v;
    else if (!strcmp(name, "GRAPHCENTERY")) r->center.y = v;
    else { fprintf(stderr, "new_col_set_d: campo desconocido %s\n", name); abort(); }
}

void new_col_end(void) {
    for (int i = 0; i < n_objs; i++) {                         /* el mas viejo primero: el ultimo creado es el primero de la lista */
        bgc_instance_desc d; memset(&d, 0, sizeof d);
        d.type = spec[i].type; d.exec = noop;
        objs[i] = bgc_instance_create(&d);
        bgc_instance_attach_render(objs[i], &spec[i].r);
        bgc_instance_attach_collider(objs[i], &spec[i].col);
    }
}

void new_col_free(void) {
    for (int i = 0; i < n_objs; i++) if (objs[i] && bgc_instance_exists(objs[i])) { bgc_instance_detach_render(objs[i]); bgc_instance_destroy(objs[i]); }
    memset(objs, 0, sizeof objs); n_objs = 0;
}

int new_instance_id(int inst) { return (int)objs[inst]->h->id; }

int64_t new_col_call(int my, int64_t id, col_result *res) {
    int64_t r = bgc_gfx_collision(objs[my], id);
    bgc_collider *c = (bgc_collider *)objs[my]->collider;
    res->collider_cbox = c->collider_cbox; res->collided_id = c->collided_id; res->collided_cbox = c->collided_cbox;
    res->penetration_x = c->penetration_x; res->penetration_y = c->penetration_y;
    return r;
}

/* ---- geometria ---- */
#define RR(i) ((bgc_render *)objs[i]->render)
int64_t new_m_angle(int i, int j) { return bgc_gfx_get_angle(objs[i], objs[j]); }
double new_m_dist(int i, int j) { return bgc_gfx_get_distance(objs[i], objs[j]); }
int new_m_point(int i, double px, double py, double *x, double *y) { return bgc_gfx_get_real_point(objs[i], px, py, x, y); }
int new_m_cpoint(int i, int64_t index, double *x, double *y) { return bgc_gfx_get_real_cpoint(objs[i], index, x, y); }
int new_m_box(int i, int64_t code, double *vertices, int64_t *radius) { return bgc_gfx_get_real_box_vertex(objs[i], NULL, code, vertices, radius); }
void new_m_advance(int i, double d) { bgc_gfx_advance(objs[i], d); }
void new_m_xadvance(int i, int64_t angle, double d) { bgc_gfx_xadvance(objs[i], angle, d); }
void new_m_position(int i, double *x, double *y) { *x = RR(i)->x; *y = RR(i)->y; }

/* La colision entre frames, con el dispatcher: BGD2 reinicia el recorrido cada vez que el proceso va a ejecutarse
 * (process_exec_hook de libmod_gfx), asi que un `if (collision(...))` por frame ve la misma colision en todos los frames. */
#include <stdio.h>
static int64_t seen[5]; static int nframes; static int64_t other_type = 7;
static int exec_watch(bgc_instance *o) {
    if (nframes < 5) seen[nframes++] = bgc_gfx_collision(o, other_type);
    if (nframes >= 5) bgc_quit(0);
    o->h->frame_percent += 100;
    return 0;
}
static int exec_still(bgc_instance *o) { o->h->frame_percent += 100; return 0; }

int check_collision_frames(void) {
    static bgc_render ra, rb;
    bgc_graph *g = bgc_gfx_bitmap_new_syslib(16, 16);
    bgc_instance_desc d; memset(&d, 0, sizeof d);
    d.type = other_type; d.exec = exec_still;
    bgc_instance *b = bgc_instance_create(&d);
    d.type = 6; d.exec = exec_watch;
    bgc_instance *a = bgc_instance_create(&d);
    bgc_render_init(&ra); bgc_render_init(&rb);
    ra.x = rb.x = 30; ra.y = rb.y = 30; ra.graph = rb.graph = g->code;
    bgc_instance_attach_render(a, &ra); bgc_instance_attach_render(b, &rb);
    static bgc_collider ka; bgc_collider_init(&ka); bgc_instance_attach_collider(a, &ka);
    int64_t idb = b->h->id;
    nframes = 0;
    bgc_run();
    int ok = 1;
    for (int i = 0; i < 5; i++) ok &= seen[i] == idb;
    if (ok) printf("ok   colision entre frames: la misma colision se ve en los 5 frames\n");
    else printf("FAIL colision entre frames: %lld %lld %lld %lld %lld (esperado %lld en todos)\n", (long long)seen[0], (long long)seen[1], (long long)seen[2], (long long)seen[3], (long long)seen[4], (long long)idb);
    bgc_instance_detach_render(a); bgc_instance_destroy(a);
    bgc_instance_detach_render(b); bgc_instance_destroy(b);
    bgc_gfx_grlib_unload_map(0, g->code);
    return !ok;
}

int new_m_regionout(int i, int64_t region) { return bgc_gfx_instance_region_out(objs[i], region); }
int64_t new_glyph_get(int64_t font, int64_t c) { return bgc_gfx_font_glyph_get(font, c); }
void new_glyph_set(int64_t font, int64_t c, int64_t file, int64_t code) { bgc_gfx_font_glyph_set(font, c, bgc_gfx_bitmap_get(file, code)); }
long long bgc_font_system_glyph_get(void) { bgc_gfx_font_glyph_set(0, 'A', NULL); return bgc_gfx_font_glyph_get(0, 'A'); }

/* glyph_set sobre una fuente de hoja (la de sistema): la sustituida mide lo puesto y las demas letras siguen dibujandose.
 * Devuelve 0 si todo va bien, o el numero de la comprobacion que falla. */
int bgc_font_system_glyph_set_check(void) {
    bgc_graph *g = bgc_gfx_bitmap_new(0, 7, 11, NULL), *a, *b;
    int64_t wb = bgc_gfx_text_width(0, (const unsigned char *)"B");
    int64_t code;
    if (!g || wb <= 0) return 1;
    bgc_gfx_clear(g);
    bgc_gfx_font_glyph_set(0, 'A', g);
    code = bgc_gfx_font_glyph_get(0, 'A');
    if (code <= 0 || !(a = bgc_gfx_bitmap_get(0, code)) || a->width != 7 || a->height != 11) return 2;
    code = bgc_gfx_font_glyph_get(0, 'B');
    if (code <= 0 || !(b = bgc_gfx_bitmap_get(0, code)) || b->width <= 0) return 3;
    if (bgc_gfx_text_width(0, (const unsigned char *)"B") != wb) return 4;
    if (bgc_gfx_text_width(0, (const unsigned char *)"A") <= 0) return 5;
    bgc_gfx_bitmap_destroy(g);
    return 0;
}

void new_cursor_set(const cursor_params *p) {
    static int64_t x, y;
    bgc_cursor *c = &bgc_gfx_cursor;
    x = p->x; y = p->y; c->x = &x; c->y = &y; c->z = p->z; c->file = 0; c->graph = p->graph; c->angle = p->angle; c->flags = p->flags;
    c->region = p->region; c->size = p->size; c->size_x = p->size_x; c->size_y = p->size_y; c->clip.x = p->cx; c->clip.y = p->cy;
    c->clip.w = p->cw; c->clip.h = p->ch; c->center.x = p->centerx; c->center.y = p->centery; c->alpha = (uint8_t)p->alpha;
    c->color_r = (uint8_t)p->r; c->color_g = (uint8_t)p->g; c->color_b = (uint8_t)p->b; c->blendmode = p->blend;
}

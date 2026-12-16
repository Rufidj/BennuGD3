/*
 * Escenario de colision aleatorio y determinista, compartido por los dos mundos (no depende de nombres de ningun mundo).
 * Devuelve el volcado textual de todas las secuencias de colision; los dos mundos deben dar el MISMO texto.
 */
typedef struct { uint64_t s; } rng_t;
static uint32_t rnd(rng_t *r) { r->s = r->s * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(r->s >> 33); }
static double rf(rng_t *r, double a, double b) { return a + (b - a) * (rnd(r) % 10001) / 10000.0; }
static int64_t ri(rng_t *r, int64_t a, int64_t b) { return a + (int64_t)(rnd(r) % (uint32_t)(b - a + 1)); }

enum { NOBJ = 14, NCALLS = 40 };

/* graficos: 0 sin cajas, 1 dos cajas, 2 caja + circulo, 3 solo circulos con radios especiales */
static int64_t graph_codes[4];
static void make_graphs(void) {
    static const struct { int shape; int64_t x, y, w, h; } B1[] = { {0, 2, 3, 10, 8}, {0, 14, 1, 6, 12} };
    static const struct { int shape; int64_t x, y, w, h; } B2[] = { {0, 0, 0, 12, 10}, {1, 20, 10, 6, 0} };
    static const struct { int shape; int64_t x, y, w, h; } B3[] = { {1, 10, 10, -1, 0}, {1, 5, 20, -3, 0}, {1, POINT_UNDEFINED, POINT_UNDEFINED, 0, 0} };
    int counts[4] = { 0, 2, 2, 3 };
    for (int g = 0; g < 4; g++) {
        GRAPH *gr = bitmap_new_syslib(24 + g * 4, 20 + g * 2);
        graph_codes[g] = gr->code;
        if (counts[g]) {
            gr->cboxes = (CBOX *)calloc((size_t)counts[g], sizeof(CBOX));
            gr->ncboxes = (uint64_t)counts[g];
            for (int k = 0; k < counts[g]; k++) {
                const void *src = g == 1 ? (const void *)&B1[k] : g == 2 ? (const void *)&B2[k] : (const void *)&B3[k];
                const struct { int shape; int64_t x, y, w, h; } *b = src;
                gr->cboxes[k].code = 100 * (g + 1) + k; gr->cboxes[k].shape = b->shape; gr->cboxes[k].x = b->x; gr->cboxes[k].y = b->y;
                gr->cboxes[k].width = b->w; gr->cboxes[k].height = b->h;
            }
        }
    }
}

#include <stdarg.h>
static void dump(char *out, size_t cap, const char *fmt, ...) __attribute__((format(printf, 3, 4)));
static void dump(char *out, size_t cap, const char *fmt, ...) {
    va_list ap; size_t n = strlen(out); va_start(ap, fmt); vsnprintf(out + n, cap - n, fmt, ap); va_end(ap);
}

static void run_one(char *out, size_t cap, int my, int64_t id, const char *label) {
    col_result res; int64_t r;
    dump(out, cap, "  %s:", label);
    for (int k = 0; k < NCALLS; k++) {
        r = W_CALL(my, id, &res);
        if (!r) { dump(out, cap, " fin\n"); return; }
        dump(out, cap, " [%lld c%lld d%lld p%lld,%lld]", (long long)(r == 1 ? -1 : W_INDEX(r)), (long long)res.collider_cbox, (long long)res.collided_cbox, (long long)res.penetration_x, (long long)res.penetration_y);
    }
    dump(out, cap, " (corte)\n");
}

static void col_scenario(unsigned seed, char *out, size_t cap) {
    rng_t R = { seed * 2654435761u + 7 };
    out[0] = 0;
    W_BEGIN(NOBJ);
    for (int i = 0; i < NOBJ; i++) {
        W_SETI(i, "PROCESS_TYPE", 1 + ri(&R, 0, 2));
        W_SETI(i, "CTYPE", 0);
        W_SETI(i, "GRAPHID", graph_codes[ri(&R, 0, 3)]);
        W_SETI(i, "FILEID", 0);
        W_SETD(i, "COORDX", rf(&R, 5, 90)); W_SETD(i, "COORDY", rf(&R, 5, 60));
        double sz = rnd(&R) % 3 == 0 ? rf(&R, 40, 220) : 100.0;
        W_SETD(i, "GRAPHSIZE", sz);
        W_SETD(i, "GRAPHSIZEX", rnd(&R) % 4 == 0 ? rf(&R, 50, 200) : 100.0); W_SETD(i, "GRAPHSIZEY", rnd(&R) % 4 == 0 ? rf(&R, 50, 200) : 100.0);
        W_SETI(i, "ANGLE", rnd(&R) % 2 ? ri(&R, 0, 359999) : 0);
        W_SETI(i, "FLAGS", ri(&R, 0, 3));                            /* 1 = HMIRROR, 2 = VMIRROR */
        W_SETI(i, "CLIPW", rnd(&R) % 5 == 0 ? ri(&R, 4, 30) : 0); W_SETI(i, "CLIPH", rnd(&R) % 5 == 0 ? ri(&R, 4, 30) : 0);
        if (rnd(&R) % 3 == 0) { W_SETD(i, "GRAPHCENTERX", rf(&R, 0, 20)); W_SETD(i, "GRAPHCENTERY", rf(&R, 0, 16)); }
        else { W_SETD(i, "GRAPHCENTERX", POINT_UNDEFINED); W_SETD(i, "GRAPHCENTERY", POINT_UNDEFINED); }   /* valor por defecto del DCB */
        W_SETI(i, "CSHAPE", rnd(&R) % 3 == 0 ? 1 : 0);
        W_SETI(i, "CBOX_X", rnd(&R) % 2 ? POINT_UNDEFINED : ri(&R, 0, 6)); W_SETI(i, "CBOX_Y", rnd(&R) % 2 ? POINT_UNDEFINED : ri(&R, 0, 6));
        W_SETI(i, "CBOX_WIDTH", ri(&R, -5, 14)); W_SETI(i, "CBOX_HEIGHT", ri(&R, -5, 14));
    }
    W_END();
    for (int me = 0; me < NOBJ; me++) {
        char lab[48];
        dump(out, cap, "obj %d\n", me);
        run_one(out, cap, me, 0, "todos");
        snprintf(lab, sizeof lab, "tipo1"); run_one(out, cap, me, 1, lab);
        snprintf(lab, sizeof lab, "tipo2"); run_one(out, cap, me, 2, lab);
        snprintf(lab, sizeof lab, "id%d", (me + 3) % NOBJ); run_one(out, cap, me, W_ID((me + 3) % NOBJ), lab);
        W_MOUSE(ri(&R, 0, 95), ri(&R, 0, 63));
        run_one(out, cap, me, -1, "raton");
    }
}

/* ---- geometria de objetos: mismos objetos aleatorios, con puntos de control y resolucion ---- */
static void math_scenario(unsigned seed, char *out, size_t cap) {
    rng_t R = { seed * 2654435761u + 99 };
    int vshape[NOBJ]; int64_t vwidth[NOBJ], graph_of[NOBJ];
    out[0] = 0;
    for (int g = 0; g < 4; g++) {                            /* puntos de control: ninguno, [definidos], con uno indefinido */
        GRAPH *gr = bitmap_get(0, graph_codes[g]);
        if (g == 1) { bitmap_add_cpoint(gr, 3, 4); bitmap_add_cpoint(gr, 20, 2); }
        if (g == 2) { bitmap_add_cpoint(gr, CPOINT_UNDEFINED, CPOINT_UNDEFINED); bitmap_add_cpoint(gr, 7, 9); }
        if (g == 3) { bitmap_add_cpoint(gr, 11, 5); bitmap_add_cpoint(gr, CPOINT_UNDEFINED, CPOINT_UNDEFINED); bitmap_add_cpoint(gr, 0, 0); }
    }
    W_BEGIN(NOBJ);
    for (int i = 0; i < NOBJ; i++) {
        static const int64_t res[] = { 0, 0, 0, 1, 10, -2 };
        graph_of[i] = graph_codes[ri(&R, 0, 3)];
        vshape[i] = rnd(&R) % 3 == 0 ? 1 : 0; vwidth[i] = ri(&R, -5, 14);
        W_SETI(i, "PROCESS_TYPE", 1); W_SETI(i, "CTYPE", 0); W_SETI(i, "GRAPHID", graph_of[i]); W_SETI(i, "FILEID", 0);
        W_SETD(i, "COORDX", rf(&R, -200, 900)); W_SETD(i, "COORDY", rf(&R, -200, 600));
        W_SETD(i, "GRAPHSIZE", rnd(&R) % 3 == 0 ? rf(&R, -20, 220) : 100.0);
        W_SETD(i, "GRAPHSIZEX", rnd(&R) % 4 == 0 ? rf(&R, 50, 200) : 100.0); W_SETD(i, "GRAPHSIZEY", rnd(&R) % 4 == 0 ? rf(&R, 50, 200) : 100.0);
        W_SETI(i, "ANGLE", rnd(&R) % 4 ? ri(&R, -720000, 720000) : 0);
        W_SETI(i, "FLAGS", ri(&R, 0, 3));
        if (rnd(&R) % 3 == 0) { W_SETD(i, "GRAPHCENTERX", rf(&R, 0, 20)); W_SETD(i, "GRAPHCENTERY", rf(&R, 0, 16)); }
        else { W_SETD(i, "GRAPHCENTERX", POINT_UNDEFINED); W_SETD(i, "GRAPHCENTERY", POINT_UNDEFINED); }
        W_SETI(i, "CSHAPE", vshape[i]);
        W_SETI(i, "CBOX_X", rnd(&R) % 2 ? POINT_UNDEFINED : ri(&R, 0, 6)); W_SETI(i, "CBOX_Y", rnd(&R) % 2 ? POINT_UNDEFINED : ri(&R, 0, 6));
        W_SETI(i, "CBOX_WIDTH", vwidth[i]); W_SETI(i, "CBOX_HEIGHT", ri(&R, -5, 14));
        W_SETI(i, "RESOLUTION", res[ri(&R, 0, 5)]);
    }
    W_END();
    for (int i = 0; i < NOBJ; i++) {
        int j = (i + 5) % NOBJ;
        double x, y, v[8];
        dump(out, cap, "obj %d ang %lld dist %.9g\n", i, (long long)W_M(angle)(i, j), W_M(dist)(i, j));
        double px = rf(&R, -10, 40), py = rf(&R, -10, 40);
        x = y = -777; int r = W_M(point)(i, px, py, &x, &y);
        dump(out, cap, " punto %d %.9g %.9g\n", r, x, y);
        for (int k = -1; k <= 3; k++) { x = y = -777; r = W_M(cpoint)(i, k, &x, &y); dump(out, cap, " cp%d %d %.9g %.9g\n", k, r, x, y); }
        GRAPH *gr = bitmap_get(0, graph_of[i]);
        for (int k = -1; k < 3; k++) {
            int64_t code = k < 0 ? -1 : (gr->ncboxes > (uint64_t)k ? gr->cboxes[k].code : 12345);
            int64_t radius = -777;
            for (int q = 0; q < 8; q++) v[q] = -777;
            r = W_M(box)(i, code, v, &radius);
            dump(out, cap, " caja %lld %d", (long long)code, r);
            for (int q = 0; q < 8; q++) dump(out, cap, " %.9g", v[q]);
            /* BGD2 solo escribe el radio cuando el circulo usa un ancho especial (< 1): solo entonces se compara */
            int shape = k < 0 ? vshape[i] : (r ? (int)gr->cboxes[k].shape : 0);
            int64_t width = k < 0 ? vwidth[i] : (r ? gr->cboxes[k].width : 0);
            if (r && shape == 1 && width < 1) dump(out, cap, " radio %lld", (long long)radius);
            dump(out, cap, "\n");
        }
        W_M(advance)(i, rf(&R, -30, 30));
        W_M(xadvance)(i, ri(&R, -360000, 360000), rf(&R, -30, 30));
        W_M(position)(i, &x, &y);
        dump(out, cap, " pos %.9g %.9g\n", x, y);
    }
}

/* ---- REGION_OUT con scroll, y GLYPH_GET / GLYPH_SET sobre la fuente de sistema ---- */
static void region_scenario(unsigned seed, char *out, size_t cap) {
    rng_t R = { seed * 2654435761u + 17 };
    out[0] = 0;
    for (int r = 1; r < 5; r++) region_define(r, (int)ri(&R, -20, 40), (int)ri(&R, -20, 30), (int)ri(&R, 1, 80), (int)ri(&R, 1, 60));
    for (int k = 0; k < 6; k++) { scrolls[k].active = rnd(&R) % 2; scrolls[k].posx0 = rf(&R, -60, 60); scrolls[k].posy0 = rf(&R, -40, 40); }
    W_BEGIN(NOBJ);
    for (int i = 0; i < NOBJ; i++) {
        W_SETI(i, "PROCESS_TYPE", 1); W_SETI(i, "CTYPE", rnd(&R) % 2); W_SETI(i, "CNUMBER", rnd(&R) % 3 ? ri(&R, 0, 63) : 0);
        W_SETI(i, "GRAPHID", graph_codes[ri(&R, 0, 3)]); W_SETI(i, "FILEID", 0);
        W_SETD(i, "COORDX", rf(&R, -60, 140)); W_SETD(i, "COORDY", rf(&R, -60, 120));
        W_SETD(i, "GRAPHSIZE", rnd(&R) % 3 == 0 ? rf(&R, 40, 220) : 100.0); W_SETD(i, "GRAPHSIZEX", 100.0); W_SETD(i, "GRAPHSIZEY", 100.0);
        W_SETI(i, "ANGLE", rnd(&R) % 3 ? 0 : ri(&R, 0, 359999)); W_SETI(i, "FLAGS", ri(&R, 0, 3));
        W_SETD(i, "GRAPHCENTERX", POINT_UNDEFINED); W_SETD(i, "GRAPHCENTERY", POINT_UNDEFINED);
    }
    W_END();
    for (int i = 0; i < NOBJ; i++) {
        dump(out, cap, "obj %d:", i);
        for (int r = -1; r < 5; r++) dump(out, cap, " %d", W_M(regionout)(i, r));
        dump(out, cap, "\n");
    }
    for (int k = 0; k < 6; k++) scrolls[k].active = 0;
}

static void dump_map(char *out, size_t cap, int64_t code) {
    GRAPH *g = code ? bitmap_get(0, code) : NULL;
    if (!g) { dump(out, cap, " (sin grafico)\n"); return; }
    dump(out, cap, " %llux%llu cp", (unsigned long long)g->width, (unsigned long long)g->height);
    for (uint64_t i = 0; i < g->ncpoints; i++) dump(out, cap, " %d,%d", g->cpoints[i].x, g->cpoints[i].y);
    unsigned long long h = 14695981039346656037ull;
    for (int y = 0; y < (int)g->height; y++) for (int x = 0; x < (int)g->width; x++) { h ^= (unsigned long long)gr_get_pixel(g, x, y); h *= 1099511628211ull; }
    dump(out, cap, " h%llx\n", h);
}

static void glyph_scenario(const char *fnt, char *out, size_t cap) {
    static const int chars[] = { 'A', 'z', '0', ' ', 241 /* enie */, 200 };
    out[0] = 0;
    int64_t font = gr_font_load((char *)fnt);              /* from a file: the system font (0) does not accept GLYPH_* */
    if (font < 0) { dump(out, cap, "no carga\n"); return; }
    GRAPH *a = bitmap_new_syslib(7, 11), *b = bitmap_new_syslib(9, 5);
    gr_clear_as(a, (int)0xff00ff00); gr_clear_as(b, (int)0xff0000ff);
    bitmap_add_cpoint(b, 3, 2); bitmap_add_cpoint(b, 1, -2); bitmap_add_cpoint(b, 12, 6);
    for (int i = 0; i < 6; i++) {
        int64_t code = W_GLYPH(get)(font, chars[i]);
        dump(out, cap, "antes %d:", chars[i]); dump_map(out, cap, code);
        if (code) grlib_unload_map(0, code);
    }
    W_GLYPH(set)(font, 'A', 0, a->code);                 /* sin puntos de control: avances deducidos del tamano */
    W_GLYPH(set)(font, 'z', 0, b->code);                 /* con 3 puntos: desplazamiento y avance */
    W_GLYPH(set)(font, 241, 0, a->code);
    for (int i = 0; i < 6; i++) {
        int64_t code = W_GLYPH(get)(font, chars[i]);
        dump(out, cap, "despues %d:", chars[i]); dump_map(out, cap, code);
        if (code) grlib_unload_map(0, code);
    }
    dump(out, cap, "ancho %lld alto %lld\n", (long long)gr_text_width(font, (const unsigned char *)"Az 0"), (long long)gr_text_height(font, (const unsigned char *)"Az 0"));
    grlib_unload_map(0, a->code); grlib_unload_map(0, b->code);
}

/* ---- colision con el raton en objetos de scroll (ctype C_SCROLL + cnumber): se convierte a coordenadas de cada scroll ---- */
static void scrollmouse_scenario(unsigned seed, char *out, size_t cap) {
    rng_t R = { seed * 2654435761u + 41 };
    out[0] = 0;
    for (int r = 1; r < 5; r++) region_define(r, (int)ri(&R, 0, 40), (int)ri(&R, 0, 30), (int)ri(&R, 20, 90), (int)ri(&R, 20, 60));
    for (int k = 0; k < 6; k++) {
        scrolls[k].active = rnd(&R) % 2; scrolls[k].posx0 = (double)ri(&R, -30, 30); scrolls[k].posy0 = (double)ri(&R, -20, 20);
        scrolls[k].region = region_get(ri(&R, 0, 4));
    }
    W_BEGIN(NOBJ);
    for (int i = 0; i < NOBJ; i++) {
        W_SETI(i, "PROCESS_TYPE", 1); W_SETI(i, "CTYPE", C_SCROLL); W_SETI(i, "CNUMBER", rnd(&R) % 3 ? ri(&R, 1, 63) : 0);
        W_SETI(i, "GRAPHID", graph_codes[ri(&R, 0, 3)]); W_SETI(i, "FILEID", 0);
        W_SETD(i, "COORDX", rf(&R, 0, 90)); W_SETD(i, "COORDY", rf(&R, 0, 60));
        W_SETD(i, "GRAPHSIZE", 100.0); W_SETD(i, "GRAPHSIZEX", 100.0); W_SETD(i, "GRAPHSIZEY", 100.0);
        W_SETI(i, "ANGLE", rnd(&R) % 3 ? 0 : ri(&R, 0, 359999)); W_SETI(i, "FLAGS", ri(&R, 0, 3));
        W_SETD(i, "GRAPHCENTERX", POINT_UNDEFINED); W_SETD(i, "GRAPHCENTERY", POINT_UNDEFINED);
        W_SETI(i, "CBOX_X", POINT_UNDEFINED); W_SETI(i, "CBOX_Y", POINT_UNDEFINED);
    }
    W_END();
    for (int m = 0; m < 12; m++) {
        W_MOUSE(ri(&R, 0, 95), ri(&R, 0, 63));
        for (int i = 0; i < NOBJ; i++) { char lab[32]; snprintf(lab, sizeof lab, "m%d o%d", m, i); run_one(out, cap, i, -1, lab); }
    }
    for (int k = 0; k < 6; k++) { scrolls[k].active = 0; scrolls[k].region = NULL; }
}

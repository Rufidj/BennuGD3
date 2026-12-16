/*
 * Escena aleatoria y determinista de objetos de dibujo, compartida por los dos mundos (usa nombres de libbggfx).
 * Dos frames: tras el primero se mueven, borran y cambian objetos (el circulo y la bezier ya tienen cache de puntos).
 */
static void drawobj_frame(uint32_t *out) {
    SDL_SetRenderTarget(gRenderer, NULL);
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 255);
    SDL_RenderClear(gRenderer);
    gr_update_objects();
    gr_draw_objects();
    SDL_RenderReadPixels(gRenderer, NULL, SDL_PIXELFORMAT_ARGB8888, out, SCN_W * 4);
}

static uint32_t drnd(uint64_t *s) { *s = *s * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(*s >> 33); }
#define DR_N(a, b) ((int64_t)(a) + (int64_t)(drnd(&s) % (uint32_t)((b) - (a) + 1)))

static void drawobj_scene(unsigned seed, uint32_t *out /* 2 frames */) {
    enum { N = 22, KINDS = 11 };
    static int data[N][8 * 4];                 /* arrays prestados a los objetos multiples (SDL_Point / SDL_Rect) */
    static const int64_t blends[] = { BLEND_DISABLED, BLEND_NORMAL, BLEND_ADD };
    uint64_t s = seed * 2654435761u + 11;
    int64_t h[N];
    for (int i = 0; i < N; i++) {
        int kind = i % KINDS;
        int64_t p[9] = { DR_N(0, 90), DR_N(0, 60), DR_N(0, 90), DR_N(0, 60), DR_N(0, 90), DR_N(0, 60), DR_N(0, 90), DR_N(0, 60), DR_N(1, 8) };
        if (kind == 2 || kind == 3) { p[2] = DR_N(1, 40); p[3] = DR_N(1, 30); }
        if (kind == 4 || kind == 5) p[2] = DR_N(1, 20);
        if (kind >= 7) {
            int cnt = (int)DR_N(2, 8);
            for (int k = 0; k < cnt; k++) {
                if (kind < 9) { data[i][k * 2] = (int)DR_N(0, 90); data[i][k * 2 + 1] = (int)DR_N(0, 60); }
                else { data[i][k * 4] = (int)DR_N(0, 80); data[i][k * 4 + 1] = (int)DR_N(0, 50); data[i][k * 4 + 2] = (int)DR_N(1, 20); data[i][k * 4 + 3] = (int)DR_N(1, 15); }
            }
            p[0] = cnt; p[1] = (int64_t)(intptr_t)data[i];
        }
        int cr = (int)DR_N(40, 255), cg = (int)DR_N(40, 255), cb = (int)DR_N(40, 255), ca = (int)DR_N(60, 255);
        int64_t blend = blends[DR_N(0, 2)];
        /* circulo relleno: solo opaco y sin mezcla. Con transparencia BGD2 pinta rayas (repite puntos) y bgdcore no: test_circle */
        if (kind == 5) ca = 255, blend = BLEND_DISABLED;
        set_color(cr, cg, cb, ca, blend);
        h[i] = W_DR(new)(kind, p, DR_N(-3, 3));
    }
    set_color(1, 2, 3, 4, BLEND_DISABLED);                    /* el estado global posterior no debe afectar a los objetos */
    drawobj_frame(out);
    for (int i = 0; i < N; i++) {
        int64_t op = DR_N(0, 5);
        if (op <= 1 && i % KINDS >= 7) continue;     /* BGD2 mueve los multiples con x1/y1 sin inicializar */
        if (op <= 1) W_DR(move)(h[i], DR_N(0, 80), DR_N(0, 50));
        else if (op == 2) {
            int cr = (int)DR_N(40, 255), cg = (int)DR_N(40, 255), cb = (int)DR_N(40, 255), ca = (int)DR_N(60, 255);
            W_DR(color)(h[i], cr, cg, cb, i % KINDS == 5 ? 255 : ca);
        }
        else if (op == 3) {
            int64_t blend = blends[DR_N(0, 2)];
            W_DR(blend)(h[i], i % KINDS == 5 ? BLEND_DISABLED : blend); W_DR(z)(h[i], DR_N(-3, 3));
        }
        else if (op == 4) { W_DR(delete)(h[i]); h[i] = 0; }
    }
    drawobj_frame(out + SCN_W * SCN_H);
    W_DR(delete)(0);
}

/* ---- MAP_BLOCK_COPY aleatorio sobre un grafico, y carga de imagenes ---- */
static void blockcopy_scene(unsigned seed, uint32_t *out) {
    static const int64_t blends[] = { BLEND_DISABLED, BLEND_NORMAL, BLEND_ADD };
    uint64_t s = seed * 2654435761u + 5;
    GRAPH *src = make_sprite(32, 24, (int)DR_N(0, 2)), *dst = bitmap_new_syslib(SCN_W, SCN_H);
    grlib_add_map(0, src);
    gr_clear_as(dst, (int)0xff203040);
    if (DR_N(0, 1)) bitmap_add_cpoint(src, DR_N(0, 31), DR_N(0, 23));
    for (int k = 0; k < 6; k++) {
        int64_t p[16] = { 0, dst->code, DR_N(-10, 80), DR_N(-10, 50), 0, src->code, DR_N(-8, 30), DR_N(-8, 20), DR_N(-2, 40), DR_N(-2, 30), DR_N(0, 3),
                          DR_N(100, 255), DR_N(100, 255), DR_N(100, 255), DR_N(60, 255), blends[DR_N(0, 2)] };
        W_MAP(blockcopy)(p);
    }
    for (int k = 0; k < 3; k++) { int64_t q[8] = { 0, dst->code, 0, src->code, 0, 0 }; q[4] = DR_N(-10, 80); q[5] = DR_N(-10, 50); W_MAP(mapput)(q); }
    for (int y = 0; y < SCN_H; y++)
        for (int x = 0; x < SCN_W; x++) out[y * SCN_W + x] = (uint32_t)gr_get_pixel(dst, x, y);
    grlib_unload_map(0, src->code);
    grlib_unload_map(0, dst->code);
}

static int loadimg_digest(const char *path, uint64_t *h, int *npix) {
    int64_t code = W_MAP(loadimg)(path);
    *h = 14695981039346656037ull; *npix = 0;
    if (!code) return -1;
    GRAPH *g = bitmap_get(0, code);
    if (!g) return -1;
    *h = fnv(fnv_i(*h, (int64_t)g->width), &g->height, sizeof g->height);
    for (int64_t y = 0; y < (int64_t)g->height; y++)
        for (int64_t x = 0; x < (int64_t)g->width; x++) { int64_t c = gr_get_pixel(g, x, y); *h = fnv(*h, &c, 4); (*npix)++; }
    grlib_unload_map(0, code);
    return 0;
}

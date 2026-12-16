/*
 * Frames completos (gr_draw_frame): fondo, scroll (con camara, ratio y region), objetos de pantalla y de scroll con z,
 * alpha, color, blend, escala, rotacion, espejo, region y recorte, y fade. Compartido por los dos mundos.
 */
static uint32_t frnd(uint64_t *s) { *s = *s * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(*s >> 33); }
#define F_N(a, b) ((int64_t)(a) + (int64_t)(frnd(&s) % (uint32_t)((b) - (a) + 1)))

static void frame_grab(uint32_t *out) {
    gr_draw_frame();
    SDL_RenderReadPixels(gRenderer, NULL, SDL_PIXELFORMAT_ARGB8888, out, SCN_W * 4);
}

static void frame_scene(unsigned seed, uint32_t *out /* 3 frames */) {
    enum { NF = 10 };
    static const int64_t blends[] = { BLEND_DISABLED, BLEND_NORMAL, BLEND_NORMAL, BLEND_ADD };
    uint64_t s = seed * 2654435761u + 23;
    GRAPH *g[3], *tile = make_sprite((seed % 3) ? 48 : 180, (seed % 3) ? 40 : 130, 0), *back = make_sprite(SCN_W, SCN_H, 2), *tile2 = make_sprite(32, 24, 1);
    for (int i = 0; i < 3; i++) { g[i] = make_sprite(12 + i * 6, 10 + i * 4, i); grlib_add_map(0, g[i]); }
    grlib_add_map(0, tile); grlib_add_map(0, back); grlib_add_map(0, tile2);
    region_define(1, 8, 6, 60, 44);
    W_BACKGROUND(frnd(&s) % 2 ? back->code : 0);

    W_BEGIN(NF);
    for (int i = 0; i < NF; i++) {
        W_SETI(i, "PROCESS_TYPE", 1);
        int scrolled = F_N(0, 1);
        W_SETI(i, "CTYPE", scrolled ? C_SCROLL : C_SCREEN); W_SETI(i, "CNUMBER", 0);
        W_SETI(i, "FILEID", 0); W_SETI(i, "GRAPHID", g[F_N(0, 2)]->code);
        W_SETD(i, "COORDX", (double)F_N(-8, SCN_W + 8)); W_SETD(i, "COORDY", (double)F_N(-8, SCN_H + 8)); W_SETD(i, "COORDZ", (double)F_N(-4, 4));
        W_SETD(i, "GRAPHSIZE", F_N(0, 3) ? 100.0 : (double)F_N(40, 200)); W_SETD(i, "GRAPHSIZEX", 100.0); W_SETD(i, "GRAPHSIZEY", 100.0);
        W_SETI(i, "ANGLE", F_N(0, 2) ? 0 : F_N(0, 359999)); W_SETI(i, "FLAGS", F_N(0, 3));
        W_SETD(i, "GRAPHCENTERX", POINT_UNDEFINED); W_SETD(i, "GRAPHCENTERY", POINT_UNDEFINED);
        W_SETI(i, "ALPHA", F_N(0, 2) ? 255 : F_N(40, 220));
        W_SETI(i, "COLORR", F_N(0, 3) ? 255 : F_N(40, 255)); W_SETI(i, "COLORG", 255); W_SETI(i, "COLORB", F_N(0, 3) ? 255 : F_N(40, 255));
        W_SETI(i, "BLEND_MODE", blends[F_N(0, 3)]);
        W_SETI(i, "REGIONID", F_N(0, 3) ? 0 : 1);
        if (F_N(0, 4) == 0) { W_SETI(i, "CLIPX", 2); W_SETI(i, "CLIPY", 2); W_SETI(i, "CLIPW", F_N(4, 10)); W_SETI(i, "CLIPH", F_N(4, 10)); }
        else { W_SETI(i, "CLIPX", 0); W_SETI(i, "CLIPY", 0); W_SETI(i, "CLIPW", 0); W_SETI(i, "CLIPH", 0); }
    }
    W_END();
    W_REGISTER(NF);

    int camera = F_N(0, 3) ? 1 : 0;
    scroll_start(0, 0, tile->code, 0, frnd(&s) % 2 ? tile2->code : 0, F_N(0, 3) ? 0 : 1, F_N(0, 255), 0, 0);      /* antes: scroll_start reinicia la tabla del scroll */
    W_SCROLL_SETUP(0, tile->code, tile2->code, camera ? W_ID(0) : 0, (int)F_N(0, 200), (int)F_N(-30, 30), (int)F_N(-30, 30),
                   (int)F_N(-6, 3), F_N(0, 3) ? 0 : 1);
    /* camara: velocidad y zonas muertas (region1: dentro no se mueve; region2: acelera al salir). -1 = sin zona */
    region_define(2, 40, 28, 16, 10); region_define(3, 20, 12, 56, 40);
    W_SCROLL_CAMERA(0, F_N(0, 2) ? (int)F_N(1, 30) : 0, F_N(0, 2) ? -1 : 2, F_N(0, 1) ? -1 : 3);
    frame_grab(out);
    for (int i = 0; i < NF; i++) {                             /* mover, cambiar z y estado */
        W_SETD(i, "COORDX", (double)F_N(-8, SCN_W + 8)); W_SETD(i, "COORDZ", (double)F_N(-4, 4));
    }
    W_SCROLL_MOVE(0, (int)F_N(-40, 40), (int)F_N(-40, 40));
    scroll_update(0);
    frame_grab(out + SCN_W * SCN_H);
    gr_fade_init((int)F_N(0, 255), (int)F_N(0, 255), (int)F_N(0, 255), (int)F_N(40, 200), 0, F_N(0, 3) ? 0 : 1);
    frame_grab(out + 2 * SCN_W * SCN_H);

    gr_fade_init(0, 0, 0, 0, 0, 0);
    frame_grab(out + 3 * SCN_W * SCN_H);                       /* deja el fade apagado para el siguiente */
    scroll_stop(0);
    W_UNREGISTER(NF);
    W_BACKGROUND(0);
    for (int i = 0; i < 3; i++) grlib_unload_map(0, g[i]->code);
    grlib_unload_map(0, tile->code); grlib_unload_map(0, back->code); grlib_unload_map(0, tile2->code);
}

/* ---- cursor del raton sobre un fondo, con un objeto de dibujo a z intermedia para comprobar el orden ---- */
static void cursor_scene(unsigned seed, uint32_t *out /* 1 frame */) {
    static const int64_t blends[] = { BLEND_DISABLED, BLEND_NORMAL, BLEND_ADD };
    uint64_t s = seed * 2654435761u + 71;
    GRAPH *g = make_sprite(20, 16, (int)F_N(0, 2)), *back = make_sprite(SCN_W, SCN_H, 0);
    grlib_add_map(0, g); grlib_add_map(0, back);
    region_define(1, 8, 6, 60, 44);
    W_BACKGROUND(back->code);
    cursor_params p;
    p.x = F_N(-10, SCN_W + 10); p.y = F_N(-10, SCN_H + 10); p.z = F_N(-600, 600); p.graph = F_N(0, 7) ? g->code : 0;
    p.angle = F_N(0, 1) ? 0 : F_N(0, 359999); p.flags = F_N(0, 3); p.region = F_N(-1, 1);
    p.size = F_N(0, 1) ? 100.0 : (double)F_N(30, 220); p.size_x = F_N(0, 3) ? 100.0 : (double)F_N(50, 200); p.size_y = F_N(0, 3) ? 100.0 : (double)F_N(50, 200);
    p.cx = F_N(0, 4); p.cy = F_N(0, 4); p.cw = F_N(0, 3) ? 0 : F_N(3, 14); p.ch = F_N(0, 3) ? 0 : F_N(3, 12);
    p.centerx = F_N(0, 2) ? POINT_UNDEFINED : F_N(0, 18); p.centery = p.centerx == POINT_UNDEFINED ? POINT_UNDEFINED : F_N(0, 14);
    p.alpha = F_N(0, 2) ? 255 : F_N(40, 220); p.r = F_N(0, 3) ? 255 : F_N(40, 255); p.g = 255; p.b = F_N(0, 3) ? 255 : F_N(40, 255);
    p.blend = blends[F_N(0, 2)];
    W_CURSOR(&p);
    frame_grab(out);
    p.graph = 0; W_CURSOR(&p);
    W_BACKGROUND(0);
    grlib_unload_map(0, g->code); grlib_unload_map(0, back->code);
}

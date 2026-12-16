/*
 * Escenas de comparacion del render. Este fichero se compila DOS veces: en el "mundo original" (libbggfx de BGD2) y en el
 * "mundo bgdcore" (con orig_names_map.h, que traduce los nombres). Por eso usa los nombres de libbggfx y solo la parte de
 * la API que existe en los dos backends. Cada escena dibuja en un grafico fuera de pantalla y lo vuelca con gr_get_pixel.
 */
#define SCN_W 96
#define SCN_H 64
#define NSCENES 6

static GRAPH *make_sprite(int w, int h, int variant) {
    SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    uint32_t *px = (uint32_t *)s->pixels;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            uint32_t r = (uint32_t)(x * 255 / (w - 1)), g = (uint32_t)(y * 255 / (h - 1)), b = (uint32_t)(((x ^ y) * 37 + variant * 50) & 255), a = 255;
            int dx = 2 * x - (w - 1), dy = 2 * y - (h - 1);
            if (variant == 1 && dx * dx + dy * dy > (w - 1) * (w - 1)) a = 0;          /* esquinas transparentes */
            if (variant == 2) a = (uint32_t)(64 + (x * 3) % 192);                       /* alpha variable */
            px[y * (s->pitch / 4) + x] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    GRAPH *gr = bitmap_new(bitmap_next_code(), w, h, s);
    SDL_FreeSurface(s);
    return gr;
}

static void set_color(int r, int g, int b, int a, int64_t blend) {
    drawing_color_r = (uint8_t)r; drawing_color_g = (uint8_t)g; drawing_color_b = (uint8_t)b; drawing_color_a = (uint8_t)a;
    drawing_blend_mode = blend;
}

static void blit_at(GRAPH *dst, REGION *clip, double x, double y, int64_t flags, int64_t angle, double sx, double sy, GRAPH *g, BGD_Rect *gc,
                    int alpha, int r, int gg, int b, int64_t blend) {
    gr_blit(dst, clip, x, y, flags, angle, sx, sy, POINT_UNDEFINED, POINT_UNDEFINED, g, gc, (uint8_t)alpha, (uint8_t)r, (uint8_t)gg, (uint8_t)b, blend, NULL);
}

static void scene_primitives(GRAPH *dst) {
    gr_clear(dst);
    set_color(40, 60, 90, 255, BLEND_DISABLED);   draw_rectangle_filled(dst, NULL, 0, 0, SCN_W, SCN_H);
    set_color(255, 0, 0, 255, BLEND_DISABLED);    draw_line(dst, NULL, 2, 2, 90, 30);
    set_color(0, 255, 0, 255, BLEND_DISABLED);    draw_line(dst, NULL, 90, 2, 2, 60);
    set_color(255, 255, 0, 255, BLEND_DISABLED);  draw_rectangle(dst, NULL, 10, 10, 40, 24);
    set_color(0, 200, 255, 128, BLEND_NORMAL);    draw_rectangle_filled(dst, NULL, 30, 20, 40, 30);
    set_color(255, 255, 255, 255, BLEND_DISABLED);draw_circle(dst, NULL, 70, 20, 12, NULL, NULL);
    set_color(255, 128, 0, 255, BLEND_DISABLED);  draw_circle_filled(dst, NULL, 24, 44, 14, NULL, NULL);   /* opaco: ver test_circle */
    set_color(255, 0, 255, 255, BLEND_DISABLED);  draw_point(dst, NULL, 50, 50);  draw_point(dst, NULL, 51, 50);
    set_color(200, 200, 0, 255, BLEND_DISABLED);  draw_bezier(dst, NULL, 5, 60, 30, 5, 60, 5, 90, 60, 8, NULL, NULL);
}

static void scene_blits(GRAPH *dst) {
    GRAPH *a = make_sprite(24, 20, 0), *c = make_sprite(20, 20, 1), *d = make_sprite(16, 16, 2);
    gr_clear(dst);
    set_color(30, 30, 30, 255, BLEND_DISABLED);   draw_rectangle_filled(dst, NULL, 0, 0, SCN_W, SCN_H);
    blit_at(dst, NULL, 14, 12, 0,           0,     100, 100, a, NULL, 255, 255, 255, 255, BLEND_DISABLED);
    blit_at(dst, NULL, 40, 12, B_HMIRROR,   0,     100, 100, a, NULL, 255, 255, 255, 255, BLEND_DISABLED);
    blit_at(dst, NULL, 66, 12, B_VMIRROR,   0,     100, 100, a, NULL, 255, 255, 255, 255, BLEND_DISABLED);
    blit_at(dst, NULL, 14, 38, 0,           0,     200, 150, c, NULL, 255, 255, 255, 255, BLEND_NORMAL);
    blit_at(dst, NULL, 44, 38, 0,           45000, 100, 100, c, NULL, 255, 255, 255, 255, BLEND_NORMAL);
    blit_at(dst, NULL, 70, 38, 0,           90000, 60,  60,  c, NULL, 200, 255, 255, 255, BLEND_NORMAL);
    blit_at(dst, NULL, 86, 14, 0,           0,     100, 100, d, NULL, 128, 255, 128, 64,  BLEND_NORMAL);
    blit_at(dst, NULL, 86, 52, 0,           0,     100, 100, d, NULL, 255, 255, 255, 255, BLEND_ADD);
    BGD_Rect sub; sub.x = 4; sub.y = 4; sub.w = 12; sub.h = 8;
    blit_at(dst, NULL, 30, 56, 0,           0,     100, 100, a, &sub, 255, 255, 255, 255, BLEND_DISABLED);
    bitmap_destroy(a); bitmap_destroy(c); bitmap_destroy(d);
}

static void scene_clip_regions(GRAPH *dst) {
    GRAPH *a = make_sprite(40, 30, 0);
    gr_clear(dst);
    set_color(20, 40, 20, 255, BLEND_DISABLED);   draw_rectangle_filled(dst, NULL, 0, 0, SCN_W, SCN_H);
    REGION *r1 = region_new(10, 8, 50, 30);
    blit_at(dst, r1, 20, 20, 0, 0,     100, 100, a, NULL, 255, 255, 255, 255, BLEND_DISABLED);   /* recortado por la region */
    blit_at(dst, r1, 60, 30, 0, 30000, 100, 100, a, NULL, 255, 255, 255, 255, BLEND_NORMAL);
    set_color(255, 255, 255, 255, BLEND_DISABLED);
    draw_line(dst, r1, 0, 0, SCN_W, SCN_H);
    draw_rectangle_filled(dst, r1, 0, 30, 30, 20);
    draw_circle_filled(dst, r1, 55, 10, 20, NULL, NULL);
    region_destroy(r1);
    bitmap_destroy(a);
}

static void scene_pixels(GRAPH *dst) {
    /* put_pixel solo actua sobre graficos con surface (los creados desde una imagen), no sobre un destino de render */
    GRAPH *g = make_sprite(SCN_W, SCN_H, 0);
    for (int y = 0; y < SCN_H; y += 3)
        for (int x = 0; x < SCN_W; x += 2) gr_put_pixel(g, x, y, (int64_t)BGDCOLOR((x * 2) & 255, (y * 4) & 255, (x ^ y) & 255, 255));
    gr_put_pixel(g, -1, 5, 0x123456); gr_put_pixel(g, 5, -1, 0x123456);          /* fuera de rango: se ignoran */
    gr_put_pixel(g, SCN_W, 5, 0x123456); gr_put_pixel(g, 5, SCN_H, 0x123456);
    gr_clear(dst);
    blit_at(dst, NULL, SCN_W / 2.0, SCN_H / 2.0, 0, 0, 100, 100, g, NULL, 255, 255, 255, 255, BLEND_DISABLED);
    /* lectura directa del grafico con surface; se mezcla en la zona del destino que ya esta "pintada" para compararla tambien */
    for (int x = 0; x < SCN_W; x += 7) gr_put_pixel(dst, x, 0, (int64_t)gr_get_pixel(g, x, (x * 5) % SCN_H));
    bitmap_destroy(g);
}

static void scene_clear(GRAPH *dst) {
    gr_clear_as(dst, 0x336699);
    REGION *r = region_new(5, 5, 30, 20);
    gr_clear_region_as(dst, r, 0x993366);
    region_destroy(r);
    set_color(255, 255, 255, 255, BLEND_DISABLED);
    draw_rectangle(dst, NULL, 0, 0, SCN_W, SCN_H);
}

static void scene_text(GRAPH *dst) {
    int64_t font = 0;                                         /* fuente de sistema */
    gr_clear(dst);
    set_color(10, 10, 40, 255, BLEND_DISABLED);   draw_rectangle_filled(dst, NULL, 0, 0, SCN_W, SCN_H);
    gr_text_put(dst, NULL, NULL, font, 4, 4,  (const unsigned char *)"Hola BGD3");
    gr_text_put(dst, NULL, NULL, font, 4, 20, (const unsigned char *)"abc XYZ 0123 !?");
    REGION *r = region_new(40, 34, 40, 14);
    gr_text_put(dst, NULL, r, font, 30, 36, (const unsigned char *)"recortado por region");
    region_destroy(r);
    int64_t w = gr_text_width(font, (const unsigned char *)"Hola"), h = gr_text_height(font, (const unsigned char *)"Hola");
    set_color(255, 0, 0, 255, BLEND_DISABLED);    draw_rectangle(dst, NULL, 4, 48, w, h);        /* la caja mide lo que dice text_width/height */
    GRAPH *tb = gr_text_bitmap(font, "bitmap", 0);
    if (tb) { blit_at(dst, NULL, 70, 56, 0, 0, 100, 100, tb, NULL, 255, 255, 255, 255, BLEND_NORMAL); grlib_unload_map(0, tb->code); }
}

/* ejecuta la escena n y vuelca el destino (BGDCOLOR por pixel) */
static int scene_run(int n, uint32_t *out) {
    GRAPH *dst = bitmap_new_syslib(SCN_W, SCN_H);
    if (!dst) return -1;
    switch (n) {
        case 0: scene_primitives(dst); break;
        case 1: scene_blits(dst); break;
        case 2: scene_clip_regions(dst); break;
        case 3: scene_pixels(dst); break;
        case 4: scene_clear(dst); break;
        case 5: scene_text(dst); break;
    }
    for (int y = 0; y < SCN_H; y++)
        for (int x = 0; x < SCN_W; x++) out[y * SCN_W + x] = (uint32_t)gr_get_pixel(dst, x, y);
    grlib_unload_map(0, dst->code);         /* es de libreria: bitmap_destroy dejaria el puntero colgando en ella */
    return 0;
}

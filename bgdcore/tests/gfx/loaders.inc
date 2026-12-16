/*
 * Comparacion de los cargadores MAP/FPG/FNT: se compila en el mundo original (libmod_gfx de BGD2) y en el de bgdcore.
 * Vuelca un resumen canonico (hash FNV-1a de todos los campos y pixeles) de lo que cargo cada uno.
 */
static uint64_t fnv(uint64_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) { h ^= *b++; h *= 1099511628211ull; } return h; }
static uint64_t fnv_i(uint64_t h, int64_t v) { return fnv(h, &v, sizeof v); }

static uint64_t hash_graph(uint64_t h, GRAPH *g, int *npix) {
    if (!g) return fnv_i(h, -1);
    h = fnv_i(h, g->code); h = fnv_i(h, (int64_t)g->width); h = fnv_i(h, (int64_t)g->height);
    h = fnv(h, g->name, strnlen(g->name, sizeof g->name)); h = fnv_i(h, (int64_t)g->ncpoints);
    for (uint64_t i = 0; i < g->ncpoints; i++) { h = fnv_i(h, g->cpoints[i].x); h = fnv_i(h, g->cpoints[i].y); }
    if (g->surface) {
        SDL_Surface *s = g->surface;
        for (int y = 0; y < s->h; y++) h = fnv(h, (uint8_t *)s->pixels + (size_t)y * s->pitch, (size_t)s->w * s->format->BytesPerPixel);
        h = fnv_i(h, s->format->format);
        *npix += s->w * s->h;
    }
    return h;
}

/* kind: 0 = FPG, 1 = MAP, 2 = FNT/FNX. Devuelve 0 y rellena hash/n; -1 si no cargo. */
static int loader_digest(int kind, const char *path, uint64_t *hash, int *nobjs, int *npix) {
    uint64_t h = 14695981039346656037ull; *nobjs = 0; *npix = 0;
    if (kind == 0) {
        int64_t lib = gr_load_fpg(path);
        if (lib < 0) return -1;
        GRLIB *l = grlib_get(lib);
        if (!l) return -1;
        for (int c = 0; c < 1000 && c < l->map_reserved; c++) if (l->maps[c]) { h = hash_graph(h, l->maps[c], npix); (*nobjs)++; }
    } else if (kind == 1) {
        int64_t code = gr_load_map(path);
        if (!code) return -1;
        GRAPH *g = bitmap_get(0, code);
        if (!g) return -1;
        GRAPH tmp = *g; tmp.code = 0;                      /* el codigo es "nuevo" y depende del estado: no se compara */
        h = hash_graph(h, &tmp, npix); *nobjs = 1;
    } else {
        int64_t id = gr_font_load((char *)path);
        if (id < 0) return -1;
        FONT *f = fonts[id];
        if (!f) return -1;
        h = fnv_i(h, f->charset);
        for (int i = 0; i < 256; i++) {
            h = fnv_i(h, f->glyph[i].xadvance); h = fnv_i(h, f->glyph[i].yadvance); h = fnv_i(h, f->glyph[i].xoffset); h = fnv_i(h, f->glyph[i].yoffset);
            if (f->glyph[i].glymap) { h = hash_graph(h, f->glyph[i].glymap, npix); (*nobjs)++; }
        }
    }
    *hash = h;
    return 0;
}

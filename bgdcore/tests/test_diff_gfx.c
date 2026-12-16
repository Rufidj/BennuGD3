/*
 * libbgdcore - test DIFERENCIAL del render: la misma escena en el libbggfx ORIGINAL de BGD2 y en bgdcore, con el backend
 * SDL_Renderer por software (driver de video "dummy": sin ventana ni GPU), y comparacion pixel a pixel.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "gfx/world.h"
#include "gfx/colworld.h"

/* assets reales: [tipo 0=FPG 1=MAP 2=FNT, ruta relativa]. Los que no existan se omiten (no todos los arboles los traen). */
static const struct { int kind; const char *path; } ASSETS[] = {
    {0, "tools/main.fpg"}, {0, "games/bgd2-columns/numbers.fpg"}, {0, "games/bgd2-columns/columns.fpg"}, {0, "examples/14-scroll/test.fpg"},
    {0, "games/SudoQ/sudoq.fpg"}, {0, "games/puzsion/graphics/fondo.fpg"}, {0, "games/Echov1.3.4 (10 anniversary)/grafs/classic/level01bg.fpg"},
    {0, "games/EEEEK! EEEEEK! HOOOOOOK!!!/data/plat.fpg"}, {0, "games/EEEEK! EEEEEK! HOOOOOOK!!!/data/rayo.fpg"},
    {1, "games/BGD2-BubbleBobble/map/score.map"}, {1, "games/BGD2-BubbleBobble/map/levbub1.map"}, {1, "games/bgd2-columns/raw_assets/sprites.MAP"},
    {2, "games/bgd2-columns/columns.fnt"}, {2, "games/BGD2-BubbleBobble/fnt/lev.fnt"}, {2, "games/Echov1.3.4 (10 anniversary)/fonts/menu1.fnt"},
    {2, "examples/06-font/res/fnt2.fnt"}, {2, "examples/06-font/res/fnt7.fnt"}, {2, "pkg/USRDIR/font32-bennu.fnt"},
    {2, "games/puzsion/fonts/numscore.fnt"},
};

static int check_loaders(const char *root) {
    int fails = 0, compared = 0;
    static const char *kn[] = { "FPG", "MAP", "FNT" };
    if (!root) return 0;
    for (size_t i = 0; i < sizeof ASSETS / sizeof *ASSETS; i++) {
        char path[1024]; uint64_t ha = 0, hb = 0; int na, nb, pa, pb;
        snprintf(path, sizeof path, "%s/%s", root, ASSETS[i].path);
        FILE *f = fopen(path, "rb"); if (!f) continue; fclose(f);
        int ra = orig_loader_digest(ASSETS[i].kind, path, &ha, &na, &pa), rb = new_loader_digest(ASSETS[i].kind, path, &hb, &nb, &pb);
        compared++;
        if (ra != rb || (ra == 0 && (ha != hb || na != nb || pa != pb))) { fails++; printf("FAIL %s %s: original(ret=%d, %d objs, %d px, %016llx) bgdcore(ret=%d, %d objs, %d px, %016llx)\n", kn[ASSETS[i].kind], ASSETS[i].path, ra, na, pa, (unsigned long long)ha, rb, nb, pb, (unsigned long long)hb); }
        else printf("ok   %s %s: %s, %d objetos, %d pixeles\n", kn[ASSETS[i].kind], ASSETS[i].path, ra ? "ambos rechazan" : "identico", na, pa);
    }
    if (compared == 0) printf("(sin assets en %s: cargadores no comparados)\n", root);
    return fails;
}

/*
 * Truncated and corrupt files: the loader must not fail (ASan/UBSan would detect it) or return garbage. Not
 * compared with the original: only robustness is required.
 */
static int check_corrupt(const char *root) {
    static const struct { int kind; const char *path; } SMALL[] = {
        {0, "games/bgd2-columns/numbers.fpg"}, {0, "games/Echov1.3.4 (10 anniversary)/grafs/classic/level01bg.fpg"},
        {1, "games/BGD2-BubbleBobble/map/score.map"}, {2, "games/bgd2-columns/columns.fnt"}, {2, "games/puzsion/fonts/numscore.fnt"},
    };
    int runs = 0;
    if (!root) return 0;
    for (size_t i = 0; i < sizeof SMALL / sizeof *SMALL; i++) {
        char path[1024]; snprintf(path, sizeof path, "%s/%s", root, SMALL[i].path);
        FILE *f = fopen(path, "rb"); if (!f) continue;
        fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
        unsigned char *buf = malloc((size_t)n); if (fread(buf, 1, (size_t)n, f) != (size_t)n) { fclose(f); free(buf); continue; } fclose(f);
        uint64_t h; int a, b; unsigned seed = 12345u + (unsigned)i;
        for (int t = 0; t < 120; t++) {
            long len = n; unsigned char *c = malloc((size_t)n);
            memcpy(c, buf, (size_t)n);
            if (t < 60) len = (long)((double)n * t / 60.0);                          /* truncado en 60 puntos */
            else for (int k = 0; k < 1 + t % 5; k++) {                              /* 1..5 bytes corruptos (cabecera y datos) */
                seed = seed * 1664525u + 1013904223u; long pos = (long)((seed >> 8) % (unsigned)(t % 3 == 0 ? (n < 200 ? n : 200) : n));
                seed = seed * 1664525u + 1013904223u; c[pos] = (unsigned char)(seed >> 16);
            }
            FILE *o = fopen("corrupt.tmp", "wb"); fwrite(c, 1, (size_t)len, o); fclose(o); free(c);
            (void)new_loader_digest(SMALL[i].kind, "corrupt.tmp", &h, &a, &b); runs++;
        }
        free(buf);
    }
    remove("corrupt.tmp");
    printf("ok   %d cargas de ficheros truncados/corruptos sin fallos\n", runs);
    return 0;
}

/* Colision: m_collision.c original (instancias falsas) frente a bgc_gfx_collision, mismas escenas aleatorias. */
static int check_collision(void) {
    enum { SEEDS = 40 };
    int fails = 0, hits = 0;
    static char a[1 << 18], b[1 << 18];
    for (unsigned seed = 1; seed <= SEEDS; seed++) {
        orig_col_scenario(seed, a, sizeof a);
        new_col_scenario(seed, b, sizeof b);
        for (const char *p = a; (p = strstr(p, "[")); p++) hits++;
        if (strcmp(a, b)) {
            const char *pa = a, *pb = b; int line = 1;
            while (*pa && *pa == *pb) { if (*pa == '\n') line++; pa++; pb++; }
            fails++; printf("FAIL colision semilla %u: difieren en la linea %d\n  original: %.150s\n  bgdcore : %.150s\n", seed, line, pa, pb);
            if (fails >= 3) break;
        }
    }
    if (!fails) printf("ok   colision: %d semillas, %d colisiones, secuencias identicas (todos/tipo/id/raton, cajas y circulos, escala, rotacion, espejo)\n", SEEDS, hits);
    if (!fails && hits < 200) { printf("FAIL colision: casi no hay colisiones (%d), el test no vale\n", hits); fails++; }
    return fails;
}

/* Objetos de dibujo: m_draw.c original frente a bgc_gfx_drawing_*, leyendo la pantalla tras gr_draw_objects. */
static int check_drawobj(void) {
    enum { SEEDS = 60, PX = SCN_W * SCN_H * 2 };
    static uint32_t a[PX], b[PX];
    int fails = 0; long lit = 0;
    for (unsigned seed = 1; seed <= SEEDS; seed++) {
        memset(a, 0, sizeof a); memset(b, 0, sizeof b);
        orig_drawobj_scene(seed, a);
        new_drawobj_scene(seed, b);
        int diff = 0, first = -1;
        for (int i = 0; i < PX; i++) { if (a[i] != b[i]) { if (first < 0) first = i; diff++; } if (a[i] & 0xffffff) lit++; }
        if (diff) { printf("FAIL objetos de dibujo, semilla %u: %d pixeles distintos (primero %d: %08x / %08x)\n", seed, diff, first, a[first], b[first]); if (++fails >= 3) break; }
    }
    if (!fails && lit < SEEDS * 500L) { printf("FAIL objetos de dibujo: pantalla casi vacia (%ld pixeles), el test no vale\n", lit); fails++; }
    if (!fails) printf("ok   objetos de dibujo: %d semillas x 2 frames identicos (%ld pixeles pintados)\n", SEEDS, lit);
    return fails;
}

/* mover un objeto multiple: debe quedar igual que uno creado directamente en el destino (no comparable con BGD2) */
static int check_multimove(void) {
    static uint32_t a[SCN_W * SCN_H], b[SCN_W * SCN_H];
    int fails = 0;
    for (int kind = 7; kind <= 10; kind++) {
        int one = kind < 9 ? 2 : 4;                       /* enteros por elemento */
        int moved[3 * 4], direct[3 * 4];
        static const int base[3][2] = { { 4, 6 }, { 30, 12 }, { 18, 28 } };
        for (int k = 0; k < 3; k++) {
            int *m = moved + k * one, *d = direct + k * one;
            m[0] = base[k][0]; m[1] = base[k][1]; d[0] = base[k][0] + 21; d[1] = base[k][1] + 9;
            if (one == 4) { m[2] = d[2] = 12; m[3] = d[3] = 7; }
        }
        new_drawobj_still(kind, 3, moved, 25, 15, a);     /* crear y mover a (25,15) = origen (4,6) + (21,9) */
        new_drawobj_still(kind, 3, direct, -1, -1, b);    /* crear ya desplazado */
        int diff = 0, lit = 0;
        for (int i = 0; i < SCN_W * SCN_H; i++) { diff += a[i] != b[i]; lit += (a[i] & 0xffffff) != 0; }
        if (diff || !lit) { printf("FAIL mover objeto multiple %d: %d pixeles distintos, %d pintados\n", kind, diff, lit); fails++; }
    }
    if (!fails) printf("ok   mover objetos multiples (puntos, lineas, rectangulos)\n");
    return fails;
}

/* Geometria de objetos: m_mathgfx.c original frente a gfx/mathobj. */
static int check_math(void) {
    enum { SEEDS = 80 };
    int fails = 0; long lines = 0;
    static char a[1 << 18], b[1 << 18];
    for (unsigned seed = 1; seed <= SEEDS; seed++) {
        orig_math_scenario(seed, a, sizeof a);
        new_math_scenario(seed, b, sizeof b);
        for (const char *p = a; (p = strchr(p, '\n')); p++) lines++;
        if (strcmp(a, b)) {
            const char *pa = a, *pb = b, *la = a, *lb = b; int line = 1;
            while (*pa && *pa == *pb) { if (*pa == '\n') { line++; la = pa + 1; lb = pb + 1; } pa++; pb++; }
            printf("FAIL geometria semilla %u: linea %d\n  original: %.200s\n  bgdcore : %.200s\n", seed, line, la, lb);
            if (++fails >= 3) break;
        }
    }
    if (!fails) printf("ok   geometria de objetos: %d semillas, %ld resultados identicos (angulo, distancia, puntos, cajas, advance)\n", SEEDS, lines);
    return fails;
}

/* MAP_BLOCK_COPY y carga de imagenes (m_map.c) frente a gfx/map; guardar y recargar. */
static int check_map(const char *root) {
    enum { SEEDS = 60 };
    static uint32_t a[SCN_W * SCN_H], b[SCN_W * SCN_H];
    int fails = 0, nimg = 0; long changed = 0;
    for (unsigned seed = 1; seed <= SEEDS; seed++) {
        orig_blockcopy_scene(seed, a);
        new_blockcopy_scene(seed, b);
        int diff = 0;
        for (int i = 0; i < SCN_W * SCN_H; i++) { diff += a[i] != b[i]; changed += a[i] != a[SCN_W * SCN_H - 1]; }
        if (diff) { printf("FAIL block_copy semilla %u: %d pixeles distintos\n", seed, diff); if (++fails >= 3) break; }
    }
    if (!fails && changed < SEEDS * 200L) { printf("FAIL block_copy: casi no copia nada (%ld), el test no vale\n", changed); fails++; }
    if (!fails) printf("ok   map_block_copy: %d semillas identicas\n", SEEDS);

    static const char *PNG[] = { "examples/10-pathfind/maze2.png", "examples/10-pathfind/maze.png", "examples/17-simpleplayer/osd1.png",
                                 "games/bgd2-columns/columns.fnt" /* no es imagen: ambos deben rechazarla */ };
    for (int i = 0; root && i < 4; i++) {
        char path[1024]; uint64_t ha, hb; int pa, pb;
        snprintf(path, sizeof path, "%s/%s", root, PNG[i]);
        FILE *f = fopen(path, "rb"); if (!f) continue; fclose(f);
        int ra = orig_loadimg_digest(path, &ha, &pa), rb = new_loadimg_digest(path, &hb, &pb);
        if (ra != rb || (!ra && (ha != hb || pa != pb))) { printf("FAIL carga de imagen %s: original %d/%d px, bgdcore %d/%d px\n", PNG[i], ra, pa, rb, pb); fails++; }
        else { printf("ok   imagen %s: %s (%d pixeles)\n", PNG[i], ra ? "ambos la rechazan" : "identica", ra ? 0 : pa); nimg += !ra; }
    }
    if (root && !nimg) printf("(sin imagenes en %s)\n", root);
    return fails;
}

/* REGION_OUT y GLYPH_GET/SET frente a m_screen.c y m_fnt.c */
static int cmp_text(const char *what, const char *a, const char *b) {
    if (!strcmp(a, b)) return 0;
    const char *pa = a, *pb = b, *la = a, *lb = b;
    while (*pa && *pa == *pb) { if (*pa == '\n') { la = pa + 1; lb = pb + 1; } pa++; pb++; }
    printf("FAIL %s\n  original: %.160s\n  bgdcore : %.160s\n", what, la, lb);
    return 1;
}
/* Cursor del raton: i_mouse.c original frente a gfx/cursor */
static int check_cursor(void) {
    enum { SEEDS = 150 };
    static uint32_t a[SCN_W * SCN_H], b[SCN_W * SCN_H], first[SCN_W * SCN_H];
    int fails = 0, visible = 0;
    for (unsigned seed = 1; seed <= SEEDS && fails < 3; seed++) {
        orig_cursor_scene(seed, a);
        new_cursor_scene(seed, b);
        if (seed == 1) memcpy(first, a, sizeof a);
        int diff = 0, ch = 0;
        for (int i = 0; i < SCN_W * SCN_H; i++) { diff += a[i] != b[i]; ch += a[i] != first[i]; }
        visible += ch > 0;
        if (diff) { printf("FAIL cursor semilla %u: %d pixeles distintos\n", seed, diff); fails++; }
    }
    if (!fails && visible < SEEDS / 2) { printf("FAIL cursor: casi nunca se ve (%d)\n", visible); fails++; }
    if (!fails) printf("ok   cursor del raton: %d semillas identicas\n", SEEDS);
    return fails;
}

static int check_scrollmouse(void) {
    static char a[1 << 19], b[1 << 19];
    int fails = 0, hits = 0;
    for (unsigned seed = 1; seed <= 40 && !fails; seed++) {
        orig_scrollmouse_scenario(seed, a, sizeof a);
        new_scrollmouse_scenario(seed, b, sizeof b);
        for (const char *p = a; (p = strchr(p, '[')); p++) hits++;
        fails += cmp_text("colision con raton en scroll", a, b);
    }
    if (!fails && hits < 100) { printf("FAIL colision en scroll: casi no hay colisiones (%d)\n", hits); fails++; }
    if (!fails) printf("ok   colision con el raton en scroll: 40 semillas identicas (%d colisiones)\n", hits);
    return fails;
}

static int check_region_glyph(const char *root) {
    static char a[1 << 18], b[1 << 18];
    int fails = 0, outs = 0, ins = 0;
    for (unsigned seed = 1; seed <= 80 && fails < 3; seed++) {
        orig_region_scenario(seed, a, sizeof a);
        new_region_scenario(seed, b, sizeof b);
        for (const char *p = a; *p; p++) { if (p > a && p[-1] == ' ') { outs += *p == '1'; ins += *p == '0'; } }
        fails += cmp_text("region_out", a, b);
    }
    if (!fails && (outs < 200 || ins < 200)) { printf("FAIL region_out: poca variedad (%d fuera, %d dentro)\n", outs, ins); fails++; }
    if (!fails) printf("ok   region_out: 80 semillas identicas (%d fuera, %d dentro, con scroll)\n", outs, ins);
    int g = 0;
    char fnt[1024];
    snprintf(fnt, sizeof fnt, "%s/games/bgd2-columns/columns.fnt", root ? root : ".");
    FILE *f = root ? fopen(fnt, "rb") : NULL;
    if (!f) printf("(sin %s: glyph_get/set no comparados)\n", fnt);
    else {
        fclose(f);
        orig_glyph_scenario(fnt, a, sizeof a);
        new_glyph_scenario(fnt, b, sizeof b);
        g = cmp_text("glyph_get/set", a, b);
        if (!g && !strstr(a, "despues 65: 7x11")) { printf("FAIL glyph: el glifo sustituido no aparece: %.300s\n", a); g = 1; }
        if (!g) printf("ok   glyph_get/set: identicos\n");
    }
    if (bgc_font_system_glyph_get() <= 0) { printf("FAIL glyph_get sobre la fuente de sistema (atlas) debe devolver el recorte\n"); g++; }
    { int r = bgc_font_system_glyph_set_check(); if (r) { printf("FAIL glyph_set sobre la fuente de sistema (atlas): comprobacion %d\n", r); g++; } else printf("ok   glyph_set sobre fuente de hoja\n"); }
    return fails + g;
}

/* Frames completos: z-order, fondo, scroll y fade, frente a libbggfx original. */
static int check_frames(void) {
    enum { SEEDS = 120, PX = SCN_W * SCN_H * 4 };
    static uint32_t a[PX], b[PX];
    int fails = 0; long lit = 0, changed = 0;
    for (unsigned seed = 1; seed <= SEEDS; seed++) {
        memset(a, 0, sizeof a); memset(b, 0, sizeof b);
        orig_frame_scene(seed, a);
        new_frame_scene(seed, b);
        for (int f = 0; f < 4 && fails < 4; f++) {
            int diff = 0, first = -1;
            for (int i = f * SCN_W * SCN_H; i < (f + 1) * SCN_W * SCN_H; i++) if (a[i] != b[i]) { if (first < 0) first = i % (SCN_W * SCN_H); diff++; }
            if (diff) { int k = f * SCN_W * SCN_H + first; printf("FAIL frame semilla %u frame %d: %d pixeles (primero %d,%d): original %08x bgdcore %08x (frame anterior %08x/%08x)\n", seed, f, diff, first % SCN_W, first / SCN_W, a[k], b[k], f ? a[k - SCN_W * SCN_H] : 0, f ? b[k - SCN_W * SCN_H] : 0); fails++; }
        }
        for (int i = 0; i < SCN_W * SCN_H; i++) { lit += (a[i] & 0xffffff) != 0; changed += a[i + SCN_W * SCN_H] != a[i + 2 * SCN_W * SCN_H]; }
        if (fails >= 4) break;
    }
    if (!fails && (lit < SEEDS * 1000L || changed < SEEDS * 200L)) { printf("FAIL frames: poca cobertura (%ld pintados, %ld cambiados por el fade)\n", lit, changed); fails++; }
    if (!fails) printf("ok   frames completos: %d semillas x 4 frames identicos (fondo, scroll, camara, z, blend, regiones, fade)\n", SEEDS);
    return fails;
}

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);               /* que no se pierda la salida si un test aborta */
    static uint32_t a[NSCENES][SCN_W * SCN_H], b[NSCENES][SCN_W * SCN_H];
    int fails = 0;
    if (orig_world_init() != 0) { printf("no se pudo iniciar el mundo original\n"); return 2; }
    if (new_world_init() != 0)  { printf("no se pudo iniciar el mundo bgdcore\n"); return 2; }
    static const char *names[NSCENES] = { "primitivas", "blits (espejo, escala, rotacion, alpha, color, blend, recorte)", "regiones y recorte", "pixeles", "clear", "texto (fuente de sistema)" };
    for (int n = 0; n < NSCENES; n++) {
        if (orig_world_run(n, a[n]) != 0 || new_world_run(n, b[n]) != 0) { printf("FAIL escena %d: no se pudo ejecutar\n", n); fails++; continue; }
        int diff = 0, nonbg = 0; uint32_t first = a[n][0];
        for (int i = 0; i < SCN_W * SCN_H; i++) { if (a[n][i] != b[n][i]) { if (diff < 4) printf("  pixel %d,%d: original %08x bgdcore %08x\n", i % SCN_W, i / SCN_W, a[n][i], b[n][i]); diff++; } if (a[n][i] != first) nonbg++; }
        if (diff) { fails++; printf("FAIL escena %d (%s): %d de %d pixeles difieren\n", n, names[n], diff, SCN_W * SCN_H); }
        else if (nonbg < 100) { fails++; printf("FAIL escena %d (%s): iguales pero casi vacia (%d pixeles distintos del fondo): la comparacion no vale\n", n, names[n], nonbg); }
        else printf("ok   escena %d (%s): %d pixeles identicos (%d distintos del fondo)\n", n, names[n], SCN_W * SCN_H, nonbg);
    }
    fails += check_collision();
    fails += check_math();
    fails += check_map(argc > 1 ? argv[1] : NULL);
    fails += check_new_map();
    fails += check_video(BGC_TEST_DATA "/video");
    fails += check_frames();
    fails += check_scrollmouse();
    fails += check_cursor();
    fails += check_collision_frames();
    fails += check_region_glyph(argc > 1 ? argv[1] : NULL);
    fails += check_drawobj();
    fails += check_multimove();
    fails += check_loaders(argc > 1 ? argv[1] : NULL);
    fails += check_corrupt(argc > 1 ? argv[1] : NULL);
    new_world_exit();
    printf(fails ? "\n%d FALLOS\n" : "\ntodo OK\n", fails);
    return fails != 0;
}

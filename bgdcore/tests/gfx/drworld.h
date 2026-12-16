/* Adaptadores de objetos de dibujo para los dos mundos. kind: 0 punto, 1 linea, 2 rect, 3 rect relleno, 4 circulo,
 * 5 circulo relleno, 6 bezier (los tipos disponibles con SDL_Renderer). */
#ifndef DRWORLD_H
#define DRWORLD_H
#include <stdint.h>
#define DR_DECL(W) \
    int64_t W##_dr_new(int kind, const int64_t *p, int64_t z); \
    void W##_dr_move(int64_t h, int64_t x, int64_t y); \
    void W##_dr_delete(int64_t h);          /* 0 = todos */ \
    void W##_dr_color(int64_t h, int r, int g, int b, int a); \
    void W##_dr_blend(int64_t h, int64_t mode); \
    void W##_dr_z(int64_t h, int64_t z);
DR_DECL(orig)
DR_DECL(new)
void new_dr_position(int64_t h, int64_t *x, int64_t *y);
#endif

/* map (m_map.c / gfx/map.h): p = parametros de MAP_BLOCK_COPY con color y blend (16) */
#ifndef MAPWORLD_DECL
#define MAPWORLD_DECL
void orig_map_blockcopy(const int64_t *p);
void new_map_blockcopy(const int64_t *p);
void orig_map_mapput(const int64_t *p);
void new_map_mapput(const int64_t *p);
int64_t orig_map_loadimg(const char *path);
int64_t new_map_loadimg(const char *path);
#endif

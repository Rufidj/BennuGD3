#ifndef COLWORLD_H
#define COLWORLD_H
#include <stdint.h>
typedef struct { int64_t collider_cbox, collided_id, collided_cbox, penetration_x, penetration_y; } col_result;

/* mundo original */
void orig_col_init(void);
void orig_col_mouse(int64_t x, int64_t y);
void orig_col_begin(int n);
void orig_col_set_i(int i, const char *name, int64_t v);
void orig_col_set_d(int i, const char *name, double v);
void orig_col_end(void);
int64_t orig_col_call(int my, int64_t id, col_result *res);
int orig_instance_id(int inst);

/* mundo bgdcore */
void new_col_mouse(int64_t x, int64_t y);
void new_col_begin(int n);
void new_col_set_i(int i, const char *name, int64_t v);
void new_col_set_d(int i, const char *name, double v);
void new_col_end(void);
int64_t new_col_call(int my, int64_t id, col_result *res);
int new_instance_id(int inst);
void new_col_free(void);
typedef struct { int64_t x, y, z, graph, angle, flags, region; double size, size_x, size_y; int64_t cx, cy, cw, ch, centerx, centery;
                 int64_t alpha, r, g, b, blend; } cursor_params;
void orig_cursor_init(void);
void orig_cursor_set(const cursor_params *p);
void new_cursor_set(const cursor_params *p);
int orig_m_regionout(int i, int64_t region);
int new_m_regionout(int i, int64_t region);
int64_t orig_glyph_get(int64_t font, int64_t c);
int64_t new_glyph_get(int64_t font, int64_t c);
void orig_glyph_set(int64_t font, int64_t c, int64_t file, int64_t code);
void new_glyph_set(int64_t font, int64_t c, int64_t file, int64_t code);
int check_collision_frames(void);

/* geometria de objetos (m_mathgfx.c / gfx/mathobj.h) */
#define MATH_DECL(W) \
    int64_t W##_m_angle(int i, int j); \
    double  W##_m_dist(int i, int j); \
    int     W##_m_point(int i, double px, double py, double *x, double *y); \
    int     W##_m_cpoint(int i, int64_t index, double *x, double *y); \
    int     W##_m_box(int i, int64_t code, double *vertices, int64_t *radius); \
    void    W##_m_advance(int i, double d); \
    void    W##_m_xadvance(int i, int64_t angle, double d); \
    void    W##_m_position(int i, double *x, double *y);
MATH_DECL(orig)
MATH_DECL(new)
#endif

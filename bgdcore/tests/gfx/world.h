#ifndef WORLD_H
#define WORLD_H
#define SCN_W 96
#define SCN_H 64
#define NSCENES 6
int  orig_world_init(void);  int orig_world_run(int n, uint32_t *out);
int  new_world_init(void);   int new_world_run(int n, uint32_t *out);  void new_world_exit(void);
int orig_loader_digest(int kind, const char *path, uint64_t *h, int *nobjs, int *npix);
int new_loader_digest(int kind, const char *path, uint64_t *h, int *nobjs, int *npix);
void orig_col_scenario(unsigned seed, char *out, size_t cap);
void new_col_scenario(unsigned seed, char *out, size_t cap);
void orig_math_scenario(unsigned seed, char *out, size_t cap);
void new_math_scenario(unsigned seed, char *out, size_t cap);
void orig_drawobj_scene(unsigned seed, uint32_t *out);
void orig_blockcopy_scene(unsigned seed, uint32_t *out);
void new_blockcopy_scene(unsigned seed, uint32_t *out);
int orig_loadimg_digest(const char *path, uint64_t *h, int *npix);
int new_loadimg_digest(const char *path, uint64_t *h, int *npix);
int check_new_map(void);
int check_video(const char *dir);
void orig_region_scenario(unsigned seed, char *out, size_t cap);
void new_region_scenario(unsigned seed, char *out, size_t cap);
void orig_glyph_scenario(const char *fnt, char *out, size_t cap);
void new_glyph_scenario(const char *fnt, char *out, size_t cap);
long long bgc_font_system_glyph_get(void);
int bgc_font_system_glyph_set_check(void);
void orig_frame_scene(unsigned seed, uint32_t *out);
void new_frame_scene(unsigned seed, uint32_t *out);
void orig_scrollmouse_scenario(unsigned seed, char *out, size_t cap);
void new_scrollmouse_scenario(unsigned seed, char *out, size_t cap);
void orig_cursor_scene(unsigned seed, uint32_t *out);
void new_cursor_scene(unsigned seed, uint32_t *out);
void new_drawobj_scene(unsigned seed, uint32_t *out);
void new_drawobj_still(int kind, int count, int *data, int x, int y, uint32_t *out);
#endif

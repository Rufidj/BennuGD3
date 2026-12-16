/* shaders: liberar lo que aun se usa, imagen de un grafico liberado, herencia entre fotogramas y mensaje de error.
   Necesita display con GL (solo SDL_GPU). Conviene pasarlo tambien con BGDCORE_SANITIZE. */
#include <stdio.h>
#include <string.h>
#include <bgdcore/bgdcore.h>
#include <bgdcore/gfx.h>

static const char *VS =
    "#version 130\n"
    "attribute vec3 bgd_Vertex; attribute vec2 bgd_TexCoord; attribute vec4 bgd_Color;\n"
    "uniform mat4 bgd_ModelViewProjectionMatrix; varying vec2 t;\n"
    "void main(){ t = bgd_TexCoord; gl_Position = bgd_ModelViewProjectionMatrix * vec4(bgd_Vertex, 1.0); }\n";
static const char *FS =
    "#version 130\n"
    "uniform sampler2D mask; varying vec2 t; void main(){ gl_FragColor = texture2D(mask, t); }\n";

static int fallos = 0;
#define CHECK(c, que) do { if (!(c)) { printf("FALLO %s\n", que); fallos++; } } while (0)

int main(void) {
    bgc_config cfg;
    bgc_shader *s;
    bgc_shader_parameters *p;
    bgc_graph *g;
    int mask;

    memset(&cfg, 0, sizeof cfg);
    cfg.struct_size = sizeof cfg;
    cfg.flags = BGC_INIT_GFX;
    if (bgc_init(&cfg) || bgc_gfx_set_mode(64, 64, 0) < 0) { puts("FALLO sin video"); return 1; }

    s = bgc_gfx_shader_create((char *)"#version 130\nesto no es glsl", (char *)FS);
    CHECK(!s && strncmp(bgc_gfx_shader_get_message(), "vertex: ", 8) == 0, "mensaje de error del vertex");
    s = bgc_gfx_shader_create((char *)VS, (char *)FS);
    CHECK(s && !*bgc_gfx_shader_get_message(), "crear (y mensaje vacio)");
    if (!s) return 1;
    mask = bgc_gfx_shader_getuniformlocation(s, "mask");

    /* imagen por identificador: sigue valiendo (no hay puntero) aunque el grafico se libere */
    g = bgc_gfx_bitmap_new_syslib(8, 8);
    p = bgc_gfx_shader_create_parameters(1);
    CHECK(bgc_gfx_shader_set_param_image(p, mask, 0, g->code, 1) == 0, "parametro de imagen");
    bgc_gfx_shader_activate(s);
    bgc_gfx_shader_apply_parameters(p);
    bgc_gfx_bitmap_destroy(g);
    bgc_gfx_shader_apply_parameters(p);

    /* parametros liberados: inofensivos, y liberar dos veces tambien */
    bgc_gfx_shader_free_parameters(p);
    bgc_gfx_shader_free_parameters(p);
    bgc_gfx_shader_apply_parameters(p);
    CHECK(bgc_gfx_shader_set_param_image(p, mask, 0, 1, 1) == 1, "no admite parametros tras liberar");

    /* el fotograma no deja un shader puesto para lo siguiente */
    bgc_gfx_shader_activate(s);
    bgc_gfx_draw_frame();
    CHECK(!bgc_gfx_g_current_shader, "tras el fotograma no queda shader");

    /* liberar el que esta puesto, y volver a activarlo o preguntarle despues */
    bgc_gfx_shader_activate(s);
    bgc_gfx_shader_free(s);
    CHECK(!bgc_gfx_g_current_shader, "liberar el actual lo quita");
    bgc_gfx_shader_activate(s);
    CHECK(!bgc_gfx_g_current_shader, "uno liberado no se activa");
    CHECK(bgc_gfx_shader_getuniformlocation(s, "mask") == -1, "uno liberado no tiene uniforms");
    bgc_gfx_shader_free(s);

    bgc_shutdown();
    printf(fallos ? "%d fallos\n" : "ok   shaders\n", fallos);
    return fallos ? 1 : 0;
}

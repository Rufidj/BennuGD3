/*
 * Fuente UNICA de los locals que el core necesita en cada objeto: componente de render (bgc_render) y de colision (bgc_collider).
 * De cada tabla salen dos cosas, de modo que no pueden diverger:
 *   - la struct de C (bgdcore/gfx/state.h), con huecos de 8 bytes por campo como los locals del DCB;
 *   - el texto de declaracion de locals que el compilador de BennuGD (bgdc) ve en `locals_def` de libmod_gfx.
 * Cada entrada es X((declaracion C entre parentesis), "texto DCB"). Las comas de la declaracion C van dentro del parentesis.
 * Formato (lo esperado, no un descuido): los campos tienen el formato del DCB para que BGD y C compartan la memoria sin copiar: x, y, size...
 * son `double`, angle y los enteros son int64_t, y los colores/alpha ocupan 8 bytes (uint8_t + relleno). Cambiarlo rompe la copia cero con BGD;
 * para quien no quiera ese formato basta con las funciones de bgdcore/gfx/object.h y state_access.h.
 * Este fichero no incluye nada: lo pueden usar el compilador y los modulos. Los nombres POINT_UNDEFINED, SHAPE_BOX, GRAPH_SIZE y
 * G_RECT/G_POINTD/G_CUSTOM_BLENDMODE son constantes y tipos DCB que define libmod_gfx; BGC_BLEND_DISABLED lo define el core.
 */
#ifndef BGDCORE_GFX_RENDER_LAYOUT_H
#define BGDCORE_GFX_RENDER_LAYOUT_H

#define BGC_LAYOUT_UNPAREN(...)  __VA_ARGS__
#define BGC_LAYOUT_STR2(x)       #x
#define BGC_LAYOUT_STR(x)        BGC_LAYOUT_STR2(x)

/* ---- render (312 bytes) ---- */
#define BGC_RENDER_FIELDS(X)                                                                                                    \
    /* ctype: 0 = pantalla (C_SCREEN), 1 = scroll (C_SCROLL), otros = hooks de modulos */                                       \
    X((int64_t ctype, cnumber, csubtype;),                                                                                      \
      "INT ctype;\n" "INT cnumber;\n" "INT csubtype;\n")                                                                        \
    X((double x, y, z;),                                                                                                        \
      "DOUBLE x=0;\n" "DOUBLE y=0;\n" "DOUBLE z=0.0;\n")                                                                        \
    /* grafico a dibujar: libreria + codigo */                                                                                  \
    X((int64_t file, graph;),                                                                                                   \
      "INT file;\n" "INT graph;\n")                                                                                             \
    /* escala en % (100 = normal) */                                                                                            \
    X((double size;),                                                                                                           \
      "DOUBLE size=100.0;\n")                                                                                                   \
    /* angle en milesimas de grado; flags = BGC_B_* */                                                                          \
    X((int64_t angle; int64_t flags; int64_t region; int64_t resolution;),                                                      \
      "INT angle;\n" "INT flags;\n" "INT region;\n" "INT resolution;\n")                                                        \
    /* si ambos son 100 se usa size */                                                                                          \
    X((double size_x, size_y;),                                                                                                 \
      "DOUBLE size_x=100.0;\n" "DOUBLE size_y=100.0;\n")                                                                        \
    /* (intptr_t) tabla [n, g0, g1...]: grafico por angulo (negativo = espejado) */                                             \
    X((int64_t xgraph;),                                                                                                        \
      "INT POINTER xgraph;\n")                                                                                                  \
    /* si graph != 0, se dibuja EN ese grafico en vez de en pantalla */                                                         \
    X((int64_t render_file, render_graph;),                                                                                     \
      "INT render_file=0;\n" "INT render_graph=0;\n")                                                                           \
    X((struct { int64_t x, y, w, h; } clip;),                                                                                   \
      "G_RECT clip=0, 0, 0, 0;\n")                                                                                              \
    /* BGC_POINT_UNDEFINED = centro del grafico */                                                                              \
    X((struct { double x, y; } center;),                                                                                        \
      "G_POINTD center = POINT_UNDEFINED, POINT_UNDEFINED;\n")                                                                  \
    X((uint8_t alpha;   uint8_t pad_alpha[7];),                                                                                 \
      "BYTE alpha=255;\n")                                                                                                      \
    X((uint8_t color_r; uint8_t pad_r[7];),                                                                                     \
      "BYTE color_r=255;\n")                                                                                                    \
    X((uint8_t color_g; uint8_t pad_g[7];),                                                                                     \
      "BYTE color_g=255;\n")                                                                                                    \
    X((uint8_t color_b; uint8_t pad_b[7];),                                                                                     \
      "BYTE color_b=255;\n")                                                                                                    \
    X((struct { int64_t object_id; int64_t xgraph_flags; } reserved;),                                                          \
      "STRUCT _render_reserved_\n" "   INT object_id=0;\n" "   INT xgraph_flags;\n" "END\n")                                    \
    X((int64_t blendmode;),                                                                                                     \
      "INT blendmode=" BGC_LAYOUT_STR(BGC_BLEND_DISABLED) ";\n")                                                                \
    X((bgc_custom_blendmode custom_blendmode;),                                                                                 \
      "G_CUSTOM_BLENDMODE custom_blendmode;\n")                                                                                 \
    /* (intptr_t) bgc_shader * y bgc_shader_parameters * */                                                                     \
    X((int64_t shader;),                                                                                                        \
      "UINT * shader=NULL;\n")                                                                                                  \
    X((int64_t shader_params;),                                                                                                 \
      "INT * shader_params=NULL;\n")

/* ---- colision (136 bytes) ---- */
#define BGC_COLLIDER_FIELDS(X)                                                                                                  \
    /* recorrido en curso (interno): mode -1 sin recorrido, 0 raton, 1 un objeto, 2 todos, 3 por tipo; context = (intptr_t) */  \
    X((int64_t mode; int64_t type_scan, id_scan; int64_t context; int64_t id_scroll, idx_a, idx_b;),                            \
      "STRUCT __collision_reserved\n"                                                                                           \
      "   INT mode = -1;\n" "   UINT type_scan;\n" "   UINT id_scan;\n" "   UINT * context = NULL;\n"                           \
      "   UINT id_scroll;\n" "   UINT idx_cboxA;\n" "   UINT idx_cboxB;\n" "END\n")                                             \
    /* caja virtual, usada si el grafico no tiene cajas; x/y POINT_UNDEFINED, ancho/alto 0 = tamano del grafico */              \
    X((int64_t shape;),                                                                                                         \
      "INT cshape = SHAPE_BOX;\n")                                                                                              \
    X((int64_t cbox_x, cbox_y, cbox_width, cbox_height;),                                                                       \
      "G_RECT cbox = POINT_UNDEFINED, POINT_UNDEFINED, GRAPH_SIZE, GRAPH_SIZE;\n")                                              \
    /* resultado de la ultima colision */                                                                                       \
    X((int64_t collider_cbox, collided_id, collided_cbox, penetration_x, penetration_y;),                                       \
      "STRUCT collision_info\n"                                                                                                 \
      "   INT collider_cbox;\n" "   INT collided_id;\n" "   INT collided_cbox;\n" "   INT penetration_x;\n"                     \
      "   INT penetration_y;\n" "END\n")

/* Los dos usos: cuerpo de la struct y texto DCB. */
#define BGC_LAYOUT_AS_C(c, dcb)    BGC_LAYOUT_UNPAREN c
#define BGC_LAYOUT_AS_DCB(c, dcb)  dcb

#define BGC_RENDER_DCB_TEXT    BGC_RENDER_FIELDS(BGC_LAYOUT_AS_DCB)
#define BGC_COLLIDER_DCB_TEXT  BGC_COLLIDER_FIELDS(BGC_LAYOUT_AS_DCB)

#endif

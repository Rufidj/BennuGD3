/*
 * Fuente UNICA de la cabecera de instancia (bgc_header): los locals predefinidos de todo proceso BGD (id, type, father...).
 * De esta tabla salen la struct de C (bgdcore/instance.h) y el texto DCB de `locals_def` del compilador (bgdapps/bgdc/main_core.c).
 * Cada entrada es X((declaracion C entre parentesis), "texto DCB"). Sin includes: lo puede usar el compilador.
 * STATUS_RUNNING es una constante del compilador.
 */
#ifndef BGDCORE_HEADER_LAYOUT_H
#define BGDCORE_HEADER_LAYOUT_H

#include <bgdcore/gfx/render_layout.h>   /* solo macros: BGC_LAYOUT_AS_C / BGC_LAYOUT_AS_DCB */

#define BGC_HEADER_ID_FIELDS(X)   X((int64_t id;), "int id;\n")

/* offsets 8..40 (en DCB: STRUCT reserved) */
#define BGC_HEADER_RESERVED_FIELDS(X) \
    X((int64_t type;),            "int process_type;\n") \
    X((int64_t frame_percent;),   "int frame_percent;\n") \
    X((int64_t status;),          "int status = STATUS_RUNNING;\n") \
    X((int64_t saved_status;),    "int saved_status = STATUS_RUNNING;\n") \
    X((int64_t saved_priority;),  "int saved_priority;\n")

/* offsets 48..80; son = hijo mas joven; todos son IDS, no punteros */
#define BGC_HEADER_TAIL_FIELDS(X) \
    X((int64_t father;),   "int father;\n") \
    X((int64_t son;),      "int son;\n") \
    X((int64_t smallbro;), "int smallbro;\n") \
    X((int64_t bigbro;),   "int bigbro;\n") \
    X((int64_t priority;), "int priority;\n")

/* locals predefinidos de SOLO LECTURA: bgdc da error al escribirlos (=, +=, ++, --, &) o al redeclararlos como parametro/variable */
#define BGC_HEADER_READONLY_NAMES "id", "father", "son", "smallbro", "bigbro"

#define BGC_HEADER_DCB_TEXT \
    BGC_HEADER_ID_FIELDS(BGC_LAYOUT_AS_DCB) \
    "STRUCT reserved\n" BGC_HEADER_RESERVED_FIELDS(BGC_LAYOUT_AS_DCB) "END\n" \
    BGC_HEADER_TAIL_FIELDS(BGC_LAYOUT_AS_DCB)

#endif

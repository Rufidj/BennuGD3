/*
 *  Colision entre objetos con componente de render (cajas y circulos del grafico, o la caja virtual del objeto).
 */
#ifndef BGC_GFX_COLLISION_H
#define BGC_GFX_COLLISION_H

#include <stdint.h>
#include <bgdcore/export.h>
#include <bgdcore/instance.h>
#include <bgdcore/config.h>

BGC_BEGIN_DECLS

#define BGC_SHAPE_BOX     0
#define BGC_SHAPE_CIRCLE  1

/* Colision de `my` con: -1 el raton, 0 cualquier objeto, un id de objeto (>= BGC_FIRST_INSTANCE_ID), u otro valor = tipo de
 * objeto. Es un iterador: devuelve el id del objeto con el que colisiona (1 con el raton) y, si se vuelve a llamar con el mismo
 * argumento, sigue por la siguiente colision; 0 cuando no hay mas. `my` necesita render y collider (bgc_instance_attach_collider);
 * el estado y el resultado estan en su bgc_collider. Sin collider devuelve 0. */
BGC_API int64_t bgc_gfx_collision( bgc_instance * my, int64_t id );
/* El dispatcher lo llama antes de ejecutar cada objeto RUNNING con render (como BGD2): el recorrido no pasa de un frame a otro.
 * Quien ejecute objetos sin el dispatcher (bgc_run) debe llamarlo. */
BGC_API void    bgc_gfx_collision_reset( bgc_instance * my );

BGC_END_DECLS

#endif

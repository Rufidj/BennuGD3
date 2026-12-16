/* Union entre las instancias de BGD y los objetos de libbgdcore (uso interno de bgdrtm). */
#ifndef BGD_DISPATCH_H
#define BGD_DISPATCH_H

#include <bgdcore/instance.h>
#include "instance_st.h"

#define BGD_INSTANCE( i ) ( ( bgc_instance * ) ( i )->core_instance )

/* callbacks del objeto de una instancia (interpreter.c) */
int  bgd_instance_exec( bgc_instance * o );
void bgd_instance_pre_exec( bgc_instance * o );

#endif

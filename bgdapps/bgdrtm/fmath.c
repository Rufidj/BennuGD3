/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Copyright (C) 2002-2006 Fenix Team (Fenix)
 *  Copyright (C) 1999-2002 José Luis Cebrián Pagüe (Fenix)
 *
 *  This file is part of Bennu Game Development
 *
 *  This software is provided 'as-is', without any express or implied
 *  warranty. In no event will the authors be held liable for any damages
 *  arising from the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not
 *     claim that you wrote the original software. If you use this software
 *     in a product, an acknowledgment in the product documentation would be
 *     appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software.
 *
 *     3. This notice may not be removed or altered from any source
 *     distribution.
 *
 */

/* BGD3: la trigonometria en milesimas de grado vive en libbgdcore (mismos resultados, verificado en bgdcore/tests/test_diff).
 * Se mantienen los nombres de bgdrtm porque los usan los modulos. */

#include "fmath.h"
#include <bgdcore/fmath.h>

void init_cos_tables() {
    bgc_fmath_init();
}

double cos_deg( int64_t x ) {
    return bgc_cos_deg( x );
}

double sin_deg( int64_t x ) {
    return bgc_sin_deg( x );
}

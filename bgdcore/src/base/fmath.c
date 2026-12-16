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

#include <math.h>
#include <bgdcore/fmath.h>

static double cos_table[90001];
static int    cos_ready = 0;

void bgc_fmath_init(void) {
    int i;
    if (cos_ready) return;
    for (i = 0; i <= 90000; i++) cos_table[i] = cos(i * BGC_PI / 180000.0);
    cos_ready = 1;
}

double bgc_cos_deg(int64_t x) {
    if (!cos_ready) bgc_fmath_init();
    if (x < 0) x = -x;
    if (x > 360000) x %= 360000;
    if (x > 270000) return cos_table[360000 - x];
    if (x > 180000) return -cos_table[x - 180000];
    if (x > 90000)  return -cos_table[180000 - x];
    return cos_table[x];
}

double bgc_sin_deg(int64_t x) {
    if (!cos_ready) bgc_fmath_init();
    if (x < 0) return -bgc_sin_deg(-(x % 360000));
    if (x > 360000) x %= 360000;
    if (x > 270000) return -cos_table[x - 270000];
    if (x > 180000) return -cos_table[270000 - x];
    if (x > 90000)  return cos_table[x - 90000];
    return cos_table[90000 - x];
}

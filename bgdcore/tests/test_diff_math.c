/*
 * Diferencial de bgdcore/math.h contra libmod_misc/m_math.c ORIGINAL de BGD2 (llamado con su convencion de params[]).
 * Cases where the two are meant to differ are left out of the comparison and checked separately.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/fmath.h>
#include <bgdcore/math.h>

typedef struct INSTANCE INSTANCE;
#define ORIG(n) int64_t libmod_misc_math_##n(INSTANCE *my, int64_t *params)
ORIG(tan); ORIG(acos); ORIG(asin); ORIG(atan); ORIG(atan2); ORIG(rad); ORIG(deg); ORIG(near_angle); ORIG(fget_angle);
ORIG(fget_dist); ORIG(mag); ORIG(get_distx); ORIG(get_disty); ORIG(clamp_double); ORIG(clamp); ORIG(between_double);
ORIG(between); ORIG(check_range_double); ORIG(check_range); ORIG(towards_double); ORIG(towards); ORIG(wrap); ORIG(lerp);
ORIG(invert_lerp); ORIG(remap_double); ORIG(remap); ORIG(normalize_double); ORIG(modulus); ORIG(sgn); ORIG(sgn2);
ORIG(frac); ORIG(decimal);

void init_cos_tables(void);               /* tabla de bgdapps/bgdrtm/fmath.c original */

static long checks, fails;
static int64_t I(double d) { int64_t i; memcpy(&i, &d, sizeof i); return i; }
static double  D(int64_t i) { double d; memcpy(&d, &i, sizeof d); return d; }
static void same_d(const char *what, double a, double b) {
    checks++;
    if (!(I(a) == I(b) || (isnan(a) && isnan(b)))) { if (fails++ < 10) printf("FAIL %s: original %.17g core %.17g\n", what, a, b); }
}
static void same_i(const char *what, int64_t a, int64_t b) {
    checks++;
    if (a != b) { if (fails++ < 10) printf("FAIL %s: original %lld core %lld\n", what, (long long)a, (long long)b); }
}

static uint64_t seed = 12345;
static uint64_t rnd(void) { seed = seed * 6364136223846793005ULL + 1442695040888963407ULL; return seed >> 17; }
static double rd(void) {
    static const double special[] = { 0.0, -0.0, 1.0, -1.0, 0.5, -2.5, 90000.0, 1e9, -1e9 };
    if (rnd() % 5 == 0) return special[rnd() % 9];
    return ((double)(int64_t)(rnd() % 2000001) - 1000000.0) / (rnd() % 2 ? 997.0 : 1.0);
}
static int64_t ri(void) {
    if (rnd() % 5 == 0) return (int64_t)(rnd() % 5) - 2;
    return (int64_t)(rnd() % 1500001) - 750000;
}

int main(void) {
    bgc_fmath_init();
    init_cos_tables();
    for (int n = 0; n < 200000; n++) {
        double a = rd(), b = rd(), c = rd(), d = rd(), e = rd();
        int64_t i = ri(), j = ri(), k = ri(), l = ri(), m = ri(), p[8];
        double unit = (double)((int64_t)(rnd() % 2001) - 1000) / 1000.0;

        p[0] = i; same_d("tan", D(libmod_misc_math_tan(NULL, p)), bgc_tan_deg(i));
        p[0] = I(unit); same_d("acos", D(libmod_misc_math_acos(NULL, p)), bgc_acos_deg(unit));
        same_d("asin", D(libmod_misc_math_asin(NULL, p)), bgc_asin_deg(unit));
        p[0] = I(a); same_d("atan", D(libmod_misc_math_atan(NULL, p)), bgc_atan_deg(a));
        same_d("sgn", D(libmod_misc_math_sgn(NULL, p)), bgc_sign(a));
        same_d("frac", D(libmod_misc_math_frac(NULL, p)), bgc_frac(a));
        same_d("decimal", D(libmod_misc_math_decimal(NULL, p)), bgc_decimal(a));
        same_i("deg", libmod_misc_math_deg(NULL, p), bgc_deg_from_rad(a));
        p[1] = I(b); same_d("atan2", D(libmod_misc_math_atan2(NULL, p)), bgc_atan2_deg(a, b));
        same_d("mag", D(libmod_misc_math_mag(NULL, p)), bgc_magnitude(a, b));
        same_d("modulus", D(libmod_misc_math_modulus(NULL, p)), bgc_modulus(a, b));
        p[2] = I(c); p[3] = I(d); p[4] = I(e);
        same_i("fget_angle", libmod_misc_math_fget_angle(NULL, p), bgc_point_angle(a, b, c, d));
        same_d("fget_dist", D(libmod_misc_math_fget_dist(NULL, p)), bgc_point_distance(a, b, c, d));
        same_d("clamp", D(libmod_misc_math_clamp_double(NULL, p)), bgc_clamp(a, b, c));
        same_i("between", libmod_misc_math_between_double(NULL, p), bgc_between(a, b, c));
        same_i("rangechk double", libmod_misc_math_check_range_double(NULL, p), bgc_range_check(a, b, c));
        same_d("lerp", D(libmod_misc_math_lerp(NULL, p)), bgc_lerp(a, b, c));
        same_d("invlerp", D(libmod_misc_math_invert_lerp(NULL, p)), bgc_inverse_lerp(a, b, c));
        same_d("remap", D(libmod_misc_math_remap_double(NULL, p)), bgc_remap(a, b, c, d, e));
        same_d("normalize", D(libmod_misc_math_normalize_double(NULL, p)), bgc_normalize(a, b, c));
        same_d("towards", D(libmod_misc_math_towards_double(NULL, p)), bgc_towards(a, b, c));
        p[0] = i; p[1] = I(a); same_d("distx", D(libmod_misc_math_get_distx(NULL, p)), bgc_distx(i, a));
        same_d("disty", D(libmod_misc_math_get_disty(NULL, p)), bgc_disty(i, a));
        p[0] = i; same_d("rad", D(libmod_misc_math_rad(NULL, p)), bgc_rad_from_deg(i));
        same_i("sgn int", libmod_misc_math_sgn2(NULL, p), bgc_sign_int(i));
        p[1] = j; p[2] = k; p[3] = l; p[4] = m;
        same_i("near_angle", libmod_misc_math_near_angle(NULL, p), bgc_near_angle(i, j, k));
        same_i("clamp int", libmod_misc_math_clamp(NULL, p), bgc_clamp_int(i, j, k));
        same_i("between int", libmod_misc_math_between(NULL, p), bgc_between_int(i, j, k));
        same_i("rangechk int", libmod_misc_math_check_range(NULL, p), bgc_range_check_int(i, j, k));
        same_i("towards int", libmod_misc_math_towards(NULL, p), bgc_towards_int(i, j, k));
        same_i("wrap", libmod_misc_math_wrap(NULL, p), bgc_wrap_int(i, j, k));
        if (j != k) same_i("remap int", libmod_misc_math_remap(NULL, p), bgc_remap_int(i, j, k, l, m));
    }
    /* los casos en los que el original falla */
    if (bgc_towards(8, 10, 4) != 10 || bgc_towards(10, 10, 4) != 10 || bgc_range_check(15, 0, 10) != 1 ||
        bgc_normalize(5, 0, 10) != 0.5 || bgc_remap_int(1, 3, 3, 7, 9) != 7) { fails++; printf("FAIL special cases\n"); }
    printf("%s (%ld comparaciones)\n", fails ? "FALLOS" : "todo OK", checks);
    return fails != 0;
}

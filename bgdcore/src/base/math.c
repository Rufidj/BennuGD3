/* libbgdcore - utilidades matematicas. Port de libmod_misc/m_math.c de BGD2 (comparado en tests/test_diff_math.c). */
#include <math.h>
#include <bgdcore/fmath.h>
#include <bgdcore/math.h>

#define TO_MILLI (180000.0 / BGC_PI)
#define LO(a, b) ((a) < (b) ? (a) : (b))
#define HI(a, b) ((a) > (b) ? (a) : (b))

double bgc_tan_deg(int64_t angle) {
    double c = bgc_cos_deg(angle);
    if (fabs(c) < 1e-15) return copysign(HUGE_VAL, c);
    return bgc_sin_deg(angle) / c;
}

double bgc_acos_deg(double v) { return acos(v) * 180000.0 / BGC_PI; }
double bgc_asin_deg(double v) { return asin(v) * 180000.0 / BGC_PI; }
double bgc_atan_deg(double v) { return atan(v) * 180000.0 / BGC_PI; }
double bgc_atan2_deg(double y, double x) { return atan2(y, x) * 180000.0 / BGC_PI; }
double bgc_rad_from_deg(int64_t angle) { return angle * BGC_PI / 180000.0; }
int64_t bgc_deg_from_rad(double rad) { return (int64_t)(rad * 180000.0 / BGC_PI); }

int64_t bgc_near_angle(int64_t angle, int64_t dest, int64_t step) {
    if (angle < dest && dest - angle > 180000) angle += 360000;
    if (angle > dest && angle - dest > 180000) angle -= 360000;
    if (angle < dest) { angle += step; if (angle > dest) angle = dest; }
    else              { angle -= step; if (angle < dest) angle = dest; }
    if (angle < 0) return angle + 360000;
    if (angle >= 360000) return angle - 360000;
    return angle;
}

int64_t bgc_point_angle(double x1, double y1, double x2, double y2) {
    double angle = atan2(-(y2 - y1), x2 - x1) * TO_MILLI;
    if (angle < 0.0) angle += 360000.0;
    return (int64_t)angle;
}

double bgc_magnitude(double dx, double dy) { return sqrt(dx * dx + dy * dy); }
double bgc_point_distance(double x1, double y1, double x2, double y2) { return bgc_magnitude(x2 - x1, y2 - y1); }
double bgc_distx(int64_t angle, double distance) { return distance * bgc_cos_deg(angle); }
double bgc_disty(int64_t angle, double distance) { return distance * -bgc_sin_deg(angle); }

double  bgc_clamp(double v, double lo, double hi) { return v < lo ? lo : v > hi ? hi : v; }
int64_t bgc_clamp_int(int64_t v, int64_t lo, int64_t hi) { return v < lo ? lo : v > hi ? hi : v; }
int bgc_between(double v, double a, double b) { return v >= LO(a, b) && v <= HI(a, b); }
int bgc_between_int(int64_t v, int64_t a, int64_t b) { return v >= LO(a, b) && v <= HI(a, b); }
int bgc_range_check(double v, double a, double b) { return v < LO(a, b) ? -1 : v > HI(a, b) ? 1 : 0; }
int bgc_range_check_int(int64_t v, int64_t a, int64_t b) { return v < LO(a, b) ? -1 : v > HI(a, b) ? 1 : 0; }

double bgc_towards(double from, double to, double step) {
    double s = step < 0.0 ? -step : step, n;
    if (from > to) { n = from - s; return n < to ? to : n; }
    n = from + s;
    return n > to ? to : n;
}

int64_t bgc_towards_int(int64_t from, int64_t to, int64_t step) {
    int64_t s = step < 0 ? -step : step, n;
    if (from > to) { n = from - s; return n < to ? to : n; }
    n = from + s;
    return n > to ? to : n;
}

int64_t bgc_wrap_int(int64_t value, int64_t lim1, int64_t lim2) {
    int64_t lo = LO(lim1, lim2), hi = HI(lim1, lim2), range = hi - lo + 1;
    return (value - lo + range) % range + lo;
}

double bgc_lerp(double x, double y, double a) { return x + a * (y - x); }
double bgc_inverse_lerp(double x, double y, double v) { return (v - x) / (y - x); }

double bgc_remap(double v, double from_lo, double from_hi, double to_lo, double to_hi) {
    return (v - from_lo) * (to_hi - to_lo) / (from_hi - from_lo) + to_lo;
}

int64_t bgc_remap_int(int64_t v, int64_t from_lo, int64_t from_hi, int64_t to_lo, int64_t to_hi) {
    if (from_hi == from_lo) return to_lo;
    return (v - from_lo) * (to_hi - to_lo) / (from_hi - from_lo) + to_lo;
}

double bgc_normalize(double v, double low, double high) { return (v - low) / (high - low); }

double bgc_modulus(double a, double b) { double m = fmod(a, b); return m < 0 ? m + b : m; }
double bgc_sign(double v) { return v < 0.0 ? -1.0 : v > 0.0 ? 1.0 : 0.0; }
int64_t bgc_sign_int(int64_t v) { return v < 0 ? -1 : v > 0 ? 1 : 0; }
double bgc_frac(double v) { return v - floor(v); }
double bgc_decimal(double v) { return v - trunc(v); }

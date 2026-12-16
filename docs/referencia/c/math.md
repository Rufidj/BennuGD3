# math

## Funciones

### `double bgc_tan_deg(int64_t angle)`

> Cabecera: ---- angulos ---- infinito (con signo) cuando el coseno es 0

<!-- contrato:Funciones:bgc_tan_deg -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_acos_deg(double v)`

> Cabecera: infinito (con signo) cuando el coseno es 0 resultado en milesimas de grado

<!-- contrato:Funciones:bgc_acos_deg -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_asin_deg(double v)`

> Cabecera: resultado en milesimas de grado

<!-- contrato:Funciones:bgc_asin_deg -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_atan_deg(double v)`

<!-- contrato:Funciones:bgc_atan_deg -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_atan2_deg(double y, double x)`

<!-- contrato:Funciones:bgc_atan2_deg -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_rad_from_deg(int64_t angle)`

> Cabecera: RAD: milesimas de grado -> radianes

<!-- contrato:Funciones:bgc_rad_from_deg -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_deg_from_rad(double rad)`

> Cabecera: RAD: milesimas de grado -> radianes DEG: radianes -> milesimas de grado (trunca)

<!-- contrato:Funciones:bgc_deg_from_rad -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_near_angle(int64_t angle, int64_t dest, int64_t step)`

> Cabecera: DEG: radianes -> milesimas de grado (trunca) acerca por el camino corto, [0,360000)

<!-- contrato:Funciones:bgc_near_angle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_point_angle(double x1, double y1, double x2, double y2)`

> Cabecera: ---- puntos (y hacia abajo, como la pantalla) ---- FGET_ANGLE

<!-- contrato:Funciones:bgc_point_angle -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_point_distance(double x1, double y1, double x2, double y2)`

> Cabecera: FGET_ANGLE

<!-- contrato:Funciones:bgc_point_distance -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_magnitude(double dx, double dy)`

<!-- contrato:Funciones:bgc_magnitude -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_distx(int64_t angle, double distance)`

<!-- contrato:Funciones:bgc_distx -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_disty(int64_t angle, double distance)`

<!-- contrato:Funciones:bgc_disty -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_clamp(double value, double lo, double hi)`

> Cabecera: ---- rangos ---- como CLAMP: no ordena los limites

<!-- contrato:Funciones:bgc_clamp -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_clamp_int(int64_t value, int64_t lo, int64_t hi)`

> Cabecera: como CLAMP: no ordena los limites

<!-- contrato:Funciones:bgc_clamp_int -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_between(double value, double lim1, double lim2)`

> Cabecera: limites en cualquier orden

<!-- contrato:Funciones:bgc_between -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_between_int(int64_t value, int64_t lim1, int64_t lim2)`

> Cabecera: limites en cualquier orden

<!-- contrato:Funciones:bgc_between_int -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_range_check(double value, double lim1, double lim2)`

> Cabecera: -1 debajo, 0 dentro, 1 encima

<!-- contrato:Funciones:bgc_range_check -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int bgc_range_check_int(int64_t value, int64_t lim1, int64_t lim2)`

> Cabecera: -1 debajo, 0 dentro, 1 encima

<!-- contrato:Funciones:bgc_range_check_int -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_towards(double from, double to, double step)`

> Cabecera: avanza hacia `to` sin pasarse; el signo de step se ignora

<!-- contrato:Funciones:bgc_towards -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_towards_int(int64_t from, int64_t to, int64_t step)`

> Cabecera: avanza hacia `to` sin pasarse; el signo de step se ignora

<!-- contrato:Funciones:bgc_towards_int -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_wrap_int(int64_t value, int64_t lim1, int64_t lim2)`

> Cabecera: envuelve en [min,max] (un solo giro hacia abajo)

<!-- contrato:Funciones:bgc_wrap_int -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_lerp(double x, double y, double a)`

> Cabecera: envuelve en [min,max] (un solo giro hacia abajo)

<!-- contrato:Funciones:bgc_lerp -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_inverse_lerp(double x, double y, double value)`

<!-- contrato:Funciones:bgc_inverse_lerp -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_remap(double value, double from_lo, double from_hi, double to_lo, double to_hi)`

<!-- contrato:Funciones:bgc_remap -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_remap_int(int64_t value, int64_t from_lo, int64_t from_hi, int64_t to_lo, int64_t to_hi)`

> Cabecera: division entera como REMAP de BGD2; si from_lo == from_hi devuelve to_lo

<!-- contrato:Funciones:bgc_remap_int -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_normalize(double value, double low, double high)`

> Cabecera: (value-low)/(high-low)

<!-- contrato:Funciones:bgc_normalize -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_modulus(double a, double b)`

> Cabecera: ---- varios ---- fmod; si sale negativo, + b

<!-- contrato:Funciones:bgc_modulus -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_sign(double v)`

> Cabecera: fmod; si sale negativo, + b

<!-- contrato:Funciones:bgc_sign -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `int64_t bgc_sign_int(int64_t v)`

<!-- contrato:Funciones:bgc_sign_int -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_frac(double v)`

> Cabecera: v - floor(v): siempre en [0,1)

<!-- contrato:Funciones:bgc_frac -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

### `double bgc_decimal(double v)`

> Cabecera: v - floor(v): siempre en [0,1) v - trunc(v): conserva el signo

<!-- contrato:Funciones:bgc_decimal -->
- **Qué hace:** 
- **Parámetros:** 
- **Devuelve:** 
- **Errores:** 
- **Notas:** 
<!-- /contrato -->

// sombreadores: crear, buscar uniforms, parametros de todos los tipos (int, float, imagen, vector, matriz), leerlos y usarlos en un proceso.
// Necesita display con GL (xvfb/Mesa). Las fuentes GLSL estan en scripts/bgd3/native/tests/res (BGD_ROOT lo exporta compare.sh).
import "libmod_gfx";
import "libmod_misc";

global
    int vec3a[5] = 1, 2, 3, 4, 5, 6;
    float vec4a[3] = 0.25, 0.5, 0.75, 1.0;
    float mat[15] = 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0;
    float v2a[1] = 0.1, 0.2;
    float v3f[5] = 0.1, 0.2, 0.3, 0.4, 0.5, 0.6;

process pintor(int sh, int pa, int gg)
begin
    x = 100; y = 100; graph = gg;
    shader = sh; shader_params = pa;
    frame; frame;
end

process main()
private
    string root; string vs; string fs; int sh; int pa; int lf; int li; int lv2; int lv3; int lv4; int lm; int lt; int lk;
    int g; int g2; int t; int n; int tr; int nr; int nc; int nm; int val;
    int pointer ip; float pointer fp;
begin
    set_mode(320, 240);
    root = getenv("BGD_ROOT"); if (root == "") root = "../.."; end
    vs = file(root + "/scripts/bgd3/native/tests/res/shader_test.vert");
    fs = file(root + "/scripts/bgd3/native/tests/res/shader_test.frag");
    say("fuentes " + (len(vs) > 0) + " " + (len(fs) > 0));
    say("lenguaje " + (shader_get_language() >= 0) + " versiones " + (shader_get_min_version() >= 0) + " " + (shader_get_max_version() >= 0));
    sh = shader_create(vs, fs);
    say("shader " + (sh != 0));
    pa = shader_create_params(8);
    say("params " + (pa != 0));

    lf = shader_get_param_location(sh, "u_f"); li = shader_get_param_location(sh, "u_i"); lv2 = shader_get_param_location(sh, "u_v2");
    lv3 = shader_get_param_location(sh, "u_v3"); lv4 = shader_get_param_location(sh, "u_v4"); lm = shader_get_param_location(sh, "u_m");
    lk = shader_get_param_location(sh, "mask"); lt = shader_get_param_location(sh, "no_existe");
    say("ubicaciones " + (lf >= 0) + " " + (li >= 0) + " " + (lv2 >= 0) + " " + (lv3 >= 0) + " " + (lv4 >= 0) + " " + (lm >= 0) + " " + (lk >= 0) + " inexistente " + lt);

    g = map_new(64, 64, 32); map_clear(0, g, rgb(200, 100, 50)); g2 = map_new(64, 64, 32); map_clear(0, g2, rgb(10, 20, 30));

    // escalares: int y float (el ultimo tipo de set_param usa float de 32 bits)
    say("set int " + shader_set_param(pa, UNIFORM_INT, li, 7));
    say("set float " + shader_set_param(pa, UNIFORM_FLOAT, lf, 1.5));
    say("set imagen " + shader_set_param(pa, SHADER_IMAGE, lk, 0, g2, 1));
    // vectores: n elementos y puntero a los datos
    say("set vec2 " + shader_set_param(pa, UNIFORM_FLOAT2_ARRAY, lv2, 1, &v2a));
    say("set vec3 " + shader_set_param(pa, UNIFORM_FLOAT3_ARRAY, lv3, 2, &v3f));
    say("set vec4 " + shader_set_param(pa, UNIFORM_FLOAT4_ARRAY, lv4, 1, &vec4a));
    // matriz: puntero, numero de matrices, filas, columnas, transpuesta
    say("set mat " + shader_set_param(pa, UNIFORM_MATRIX, lm, &mat, 1, 4, 4, 0));
    // errores: tipo que no corresponde a la variante / ubicacion -1 / parametros nulos
    say("errores " + shader_set_param(pa, UNIFORM_FLOAT, li, 1, 2) + " " + shader_set_param(pa, UNIFORM_INT, -1, 1) + " " + shader_set_param(0, UNIFORM_INT, li, 1) + " " + shader_set_param(pa, UNIFORM_INT, li, 1, 2, 3));

    // lectura de lo guardado
    n = 0; val = 0;
    say("get int " + shader_get_param(pa, li, &t, &val) + " tipo=" + (t == UNIFORM_INT) + " valor=" + val);
    say("get float " + shader_get_param(pa, lf, &t, &val) + " tipo=" + (t == UNIFORM_FLOAT));
    say("get vector " + shader_get_param(pa, lv3, &t, &n, &ip) + " tipo=" + (t == UNIFORM_FLOAT3_ARRAY) + " n=" + n);
    say("get matriz " + shader_get_param(pa, lm, &t, &ip, &nm, &nr, &nc, &tr) + " tipo=" + (t == UNIFORM_MATRIX) + " " + nm + " " + nr + " " + nc + " " + tr);
    say("get invalido " + shader_get_param(pa, -1, &t, &val) + " " + shader_get_param(0, li, &t, &val) + " " + shader_get_param(pa, 7, &t, &val));

    // uso: un proceso dibuja con el sombreador (no se puede verificar el pixel sin leer la pantalla; que no falle)
    pintor(sh, pa, g);
    frame; frame; frame;
    say("dibujado");

    say("free params " + shader_free_params(pa));
    shader_free(sh);
    shader_free(0);
    sh = shader_create("", "");
    say("shader invalido " + (sh != 0));
    let_me_alone();
    say("fin");
end

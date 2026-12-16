// GET_DIST: sin proceso, con decimales, con coordenadas negativas y con resolution.
import "libmod_gfx";
import "libmod_misc";

process quieto(double x, double y, int res)
begin
    resolution = res;
    loop frame; end
end

function ok(string n, double v, double esperado)
begin
    if (abs(v - esperado) < 0.0001) say("OK    " + n + " = " + v); else say("FALLA " + n + " = " + v + "  (esperado " + esperado + ")"); end
end

process main()
private int a, b, c, e, f;
begin
    set_mode(64, 64);
    ok("1 proceso que no existe", get_dist(999999), -1);
    ok("2 uno de los dos no existe", get_dist(id, 999999), -1);
    x = 0; y = 0;
    a = quieto(10.0, 0.0, 0);  b = quieto(0.9, 0.0, 0);  c = quieto(-2.5, 0.0, 0);
    ok("3 de 0 a 10.0", get_dist(a), 10);
    ok("4 de 0 a 0.9", get_dist(b), 0.9);
    ok("5 de 0 a -2.5", get_dist(c), 2.5);
    x = 0.9;
    ok("6 de 0.9 a 10.0", get_dist(a), 9.1);
    x = 0; y = 3.0;
    ok("7 diagonal 3-4-5", get_dist(quieto(4.0, 0.0, 0)), 5);
    e = quieto(0.0, 0.0, 10);  f = quieto(1005.0, 0.0, 10);
    ok("8 resolution 10: de 0 a 1005 (unidades de coordenada)", get_dist(e, f), 1005);
    let_me_alone();
end

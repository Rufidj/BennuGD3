// misc: trigonometria entera (sin/cos), version real de get_angle/dist, get_distx/y, towards y remap en real y entero, calloc,
// get_id/signal/signal_action (con y sin proceso destino). Mismo resultado en bgdi y nativo.
import "libmod_misc";

process hijo()
begin
    signal_action(s_kill, s_ign);          // este proceso ignora las senales de matar
    loop frame; end
end

process otro()
begin
    loop frame; end
end

process main()
private
    int i; int pointer p; int h; int o; int g; double d;
begin
    // trigonometria entera: el angulo va en milesimas de grado y el resultado en milesimas
    say("sin/cos " + sin(0) + " " + sin(30000) + " " + sin(90000) + " " + cos(0) + " " + cos(60000) + " " + cos(180000) + " " + sin(-45000));
    // version real: coordenadas de dos puntos
    say("fget_angle " + fget_angle(0.0, 0.0, 10.0, 10.0) + " " + fget_angle(5.0, 5.0, 0.0, 10.0) + " " + fget_angle(1.5, 2.5, 1.5, 2.5));
    say("dist " + dist(0.0, 0.0, 3.0, 4.0) + " " + dist(-1.5, 2.0, 2.5, -1.0));
    say("distx/y " + get_distx(0, 10.0) + " " + get_distx(90000, 10.0) + " " + get_disty(0, 10.0) + " " + get_disty(90000, 10.0) + " " + get_distx(45000, 14.5) + " " + get_disty(45000, 14.5));
    say("towards real " + towards(0.0, 10.0, 3.0) + " " + towards(10.0, 0.0, 3.0) + " " + towards(5.0, 5.5, 3.0) + " entero " + towards(0, 10, 3) + " " + towards(10, 0, 3) + " " + towards(5, 6, 3));
    say("remap real " + remap(5.0, 0.0, 10.0, 100.0, 200.0) + " " + remap(-5.0, 0.0, 10.0, 100.0, 200.0) + " entero " + remap(5, 0, 10, 100, 200) + " " + remap(10, 0, 10, -50, 50));

    // calloc: memoria a cero
    p = calloc(8, sizeof(int));
    d = 0;
    for (i = 0; i < 8; i++) d += p[i]; end
    p[3] = 33;
    say("calloc " + d + " " + p[3] + " " + p[7]);
    free(p);

    // procesos: get_id por tipo, signal_action propio y hacia otro proceso
    h = hijo(); o = otro();
    frame;
    say("get_id " + (get_id(type hijo) == h) + " " + (get_id(type otro) == o));
    signal(h, s_kill);
    frame;
    say("hijo ignora s_kill " + exists(h));
    signal_action(h, s_kill, s_dfl);       // 3 argumentos: cambiar la accion de otro proceso
    signal(h, s_kill);
    frame;
    say("hijo muerto " + exists(h));
    signal_action(o, s_freeze, s_ign);
    signal(o, s_freeze);
    frame;
    say("otro sigue " + exists(o) + " " + get_status(o));
    signal(o, s_kill);
    frame;
    say("otro muerto " + exists(o));
    let_me_alone();
    say("fin");
end

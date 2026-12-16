// DRAW_COORDS tiene que devolver la posicion real de un objeto de dibujo, tambien fuera de 0..255.
import "libmod_gfx";
import "libmod_misc";

function ver(int obj, int ex, int ey, int ez)
private int px, py, pz;
begin
    draw_coords(obj, &px, &py, &pz);
    if (px == ex && py == ey && pz == ez) say("OK    x=" + px + " y=" + py + " z=" + pz);
    else say("FALLA x=" + px + " y=" + py + " z=" + pz + "  (esperado x=" + ex + " y=" + ey + " z=" + ez + ")"); end
end

process main()
private int o;
begin
    set_mode(640, 480);
    drawing_z(10);
    o = draw_rectangle(100, 200, 10, 10);   ver(o, 100, 200, 10);
    draw_move(o, 300, 400);                 ver(o, 300, 400, 10);
    draw_move(o, -10, -1);                  ver(o, -10, -1, 10);
    drawing_z(-500);
    o = draw_rectangle(1000, 20, 10, 10);   ver(o, 1000, 20, -500);
end

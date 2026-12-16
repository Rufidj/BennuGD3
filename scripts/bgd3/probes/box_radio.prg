// BOX_GET_REAL_VERTEX de un circulo: el radio con valor explicito y por defecto, escalado, y sin puntero para el radio.
import "libmod_gfx";
import "libmod_misc";
process main()
private
    double v[7];
    int r, ret;
begin
    set_mode(64, 64);
    graph = map_new(16, 16); x = 30; y = 30;
    cshape = SHAPE_CIRCLE;

    cbox.w = 5; r = -999;
    ret = box_get_real_vertex(-1, &v[0], &r);
    say("radio explicito 5:           ret=" + ret + " radio=" + r + " centro=" + v[0] + "," + v[1]);

    size = 200; r = -999;
    ret = box_get_real_vertex(-1, &v[0], &r);
    say("radio explicito 5, size 200: ret=" + ret + " radio=" + r);

    size = 100; cbox.w = GRAPH_SIZE; r = -999;
    ret = box_get_real_vertex(-1, &v[0], &r);
    say("radio por defecto (16x16):   ret=" + ret + " radio=" + r);

    say("circulo sin puntero para el radio:");
    ret = box_get_real_vertex(-1, &v[0], NULL);
    say("   ret=" + ret + " (sigue vivo)");
end

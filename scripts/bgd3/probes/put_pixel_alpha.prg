// MAP_PUT_PIXEL escribe el color tal cual (tambien semitransparente o transparente); DRAW_POINT sigue mezclando.
import "libmod_gfx";
import "libmod_misc";

function ver(int h, string que)
private int c, r, g, b, a;
begin
    c = map_get_pixel(0, h, 3, 2);
    rgba_get(c, &r, &g, &b, &a);
    say(que + " -> " + r + "," + g + "," + b + "," + a);
end

process main()
private int h, px, py;
begin
    set_mode(64, 64);
    h = map_new(8, 8);
    map_put_pixel(0, h, 3, 2, rgba(0, 0, 255, 128));       ver(h, "put semitransparente sobre vacio  (0,0,255,128)");
    map_put_pixel(0, h, 3, 2, rgba(255, 0, 0, 255));       ver(h, "put opaco encima                  (255,0,0,255)");
    map_put_pixel(0, h, 3, 2, rgba(10, 20, 30, 40));       ver(h, "put semitransparente sobre opaco  (10,20,30,40)");
    map_put_pixel(0, h, 3, 2, rgba(0, 0, 0, 0));           ver(h, "put transparente                  (0,0,0,0)");
    map_clear(0, h, rgba(255, 0, 0, 255));
    drawing_map(0, h); drawing_color(rgba(0, 0, 255, 128)); draw_point(3, 2);
    // draw_point tiene un desplazamiento conocido en SDL2_GPU: buscar donde cae
    for (py = 0; py < 8; py++)
        for (px = 0; px < 8; px++)
            if (map_get_pixel(0, h, px, py) != rgba(255, 0, 0, 255))
                int c, r, g, b, a;
                c = map_get_pixel(0, h, px, py); rgba_get(c, &r, &g, &b, &a);
                say("draw_point semitransparente sobre rojo (mezcla) -> en (" + px + "," + py + "): " + r + "," + g + "," + b + "," + a);
            end
        end
    end
end

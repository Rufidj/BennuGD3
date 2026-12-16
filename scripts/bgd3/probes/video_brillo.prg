// Reproduce "x.ogv" y muestra el brillo medio de la pantalla en varios instantes (comparar con ffmpeg). Guarda capturas.
import "libmod_gfx";
import "libmod_misc";

function int brillo()
private int s, px, py, c, n, total;
begin
    s = screen_get();
    for (py = 2; py < 360; py += 8)
        for (px = 2; px < 640; px += 8)
            c = map_get_pixel(0, s, px, py);
            total += (((c >> 24) & 255) * 299 + ((c >> 16) & 255) * 587 + ((c >> 8) & 255) * 114) / 1000;
            n++;
        end
    end
    map_unload(0, s);
    return total / n;
end

process main()
private
    int * m; int g, i, t, s;
    int marca[4] = 1000, 3000, 6000, 12000, 20000;
begin
    set_mode(640, 360);
    set_fps(30, 0);
    m = media_load("x.ogv", &g, 5000);
    if (m == NULL) say("no carga"); exit(); end
    media_play(m);
    graph = g; x = 320; y = 180;
    while (i < 5 && t < 25000)
        frame;
        t = media_get_time(m);
        if (t >= marca[i])
            say("t=" + (marca[i] / 1000) + "s brillo=" + brillo());
            s = screen_get(); map_save(0, s, "cap" + i + ".png"); map_unload(0, s);
            i++;
        end
    end
    media_unload(m);
end

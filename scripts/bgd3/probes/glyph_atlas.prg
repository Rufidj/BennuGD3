// GLYPH_GET sobre una fuente creada desde un atlas: devuelve un mapa nuevo con el recorte. GLYPH_SET no hace nada.
// Celdas de 8x8, 32 por fila: la 'A' (65) esta en la columna 1 de la fila 2 -> (8,16).
import "libmod_gfx";
import "libmod_misc";

process main()
private int hoja, f, g, g2, m, px, py, malos, a, b;
begin
    set_mode(64, 64);
    hoja = map_new(256, 64);
    map_put_pixel(0, hoja,  8, 16, rgba(255, 0, 0, 255));
    map_put_pixel(0, hoja, 15, 23, rgba(0, 255, 0, 255));
    map_put_pixel(0, hoja, 11, 18, rgba(0, 0, 255, 128));
    map_put_pixel(0, hoja, 16, 16, rgba(255, 255, 255, 255));   // celda de la 'B': no debe salir en la 'A'
    f = fnt_new(0, hoja, CHARSET_CP850, 8, 8, 0, 255, NFB_FIXEDWIDTH);
    g = glyph_get(f, 65);
    say("atlas: codigo>0=" + (g > 0) + " tamano " + map_info(0, g, G_WIDTH) + "x" + map_info(0, g, G_HEIGHT));
    for (py = 0; py < 8; py++)
        for (px = 0; px < 8; px++)
            a = map_get_pixel(0, g, px, py); b = map_get_pixel(0, hoja, 8 + px, 16 + py);
            if (a != b) malos++; end
        end
    end
    say("atlas: pixeles distintos del recorte = " + malos);
    say("atlas: esquina=" + (map_get_pixel(0, g, 0, 0) == rgba(255, 0, 0, 255)) + " semitransparente=" + (map_get_pixel(0, g, 3, 2) == rgba(0, 0, 255, 128)));
    m = map_new(4, 4); glyph_set(f, 65, 0, m);
    g2 = glyph_get(f, 65);
    say("atlas: tras glyph_set sigue " + map_info(0, g2, G_WIDTH) + "x" + map_info(0, g2, G_HEIGHT) + ", codigo distinto=" + (g2 != g));
    g = glyph_get(0, 65);
    say("fuente del sistema: codigo>0=" + (g > 0) + " tamano " + map_info(0, g, G_WIDTH) + "x" + map_info(0, g, G_HEIGHT));
end

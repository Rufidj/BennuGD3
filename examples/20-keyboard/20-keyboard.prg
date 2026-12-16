import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

// Keyboard and mouse: everything that arrives (keys, text, position, buttons and wheel) is shown on screen and logged with say().
// Quit: ESC or OPTIONS.

global
    string texto;
    int ultimo, pulsaciones, clics, rueda_arriba, rueda_abajo;
    int minx = 9999, miny = 9999, maxx = -9999, maxy = -9999;
end

process main()
private
    int i, punta, antes, ahora;
begin
    set_mode(1280, 720);

    punta = map_new(24, 24);
    drawing_map(0, punta);
    drawing_color(rgba(255, 255, 0, 255));
    draw_circle_filled(12, 12, 11);
    drawing_map(0, 0);
    mouse.graph = punta;

    // the screen frame: the pointer must reach the four edges and not leave them
    draw_rectangle(0, 0, 1279, 719);

    write(0, 40, 40, 0, "KEYBOARD: type something (ENTER clears). Quit: ESC or OPTIONS");
    write(0, 40, 70, 0, "last key (scan_code):");   write_var(0, 300, 70, 0, ultimo);
    write(0, 40, 90, 0, "keys pressed:");            write_var(0, 300, 90, 0, pulsaciones);
    write(0, 40, 110, 0, "text:");                     write_var(0, 300, 110, 0, texto);

    write(0, 40, 170, 0, "MOUSE");
    write(0, 40, 200, 0, "x:");                         write_var(0, 300, 200, 0, mouse.x);
    write(0, 40, 220, 0, "y:");                         write_var(0, 300, 220, 0, mouse.y);
    write(0, 40, 240, 0, "left:");                 write_var(0, 300, 240, 0, mouse.left);
    write(0, 40, 260, 0, "middle:");                   write_var(0, 300, 260, 0, mouse.middle);
    write(0, 40, 280, 0, "right:");                   write_var(0, 300, 280, 0, mouse.right);
    write(0, 40, 300, 0, "clicks:");                     write_var(0, 300, 300, 0, clics);
    write(0, 40, 320, 0, "wheel up / down:");      write_var(0, 300, 320, 0, rueda_arriba); write_var(0, 360, 320, 0, rueda_abajo);
    write(0, 40, 340, 0, "x min / max:");         write_var(0, 300, 340, 0, minx); write_var(0, 360, 340, 0, maxx);
    write(0, 40, 360, 0, "y min / max:");         write_var(0, 300, 360, 0, miny); write_var(0, 360, 360, 0, maxy);

    while (!key(_ESC) && !joy_getbutton(0, JOY_BUTTON_START) && !wm_info.exit_status)
        if (keyboard.scan_code && keyboard.scan_code != i)
            ultimo = keyboard.scan_code;
            pulsaciones++;
            say("key " + keyboard.scan_code + " ascii " + keyboard.ascii);
            if (keyboard.scan_code == _ENTER) texto = ""; elif (keyboard.ascii >= 32) texto = texto + chr(keyboard.ascii); end
        end
        i = keyboard.scan_code;

        ahora = mouse.left + mouse.middle * 2 + mouse.right * 4;
        if (ahora != antes)
            if (ahora) clics++; end
            say("buttons " + ahora + " at " + mouse.x + "," + mouse.y);
            antes = ahora;
        end
        if (mouse.wheelup) rueda_arriba++; say("wheel up"); end
        if (mouse.wheeldown) rueda_abajo++; say("wheel down"); end

        if (mouse.x < minx) minx = mouse.x; end
        if (mouse.y < miny) miny = mouse.y; end
        if (mouse.x > maxx) maxx = mouse.x; end
        if (mouse.y > maxy) maxy = mouse.y; end
        frame;
    end
    say("x " + minx + ".." + maxx + "  and " + miny + ".." + maxy);
    exit();
end

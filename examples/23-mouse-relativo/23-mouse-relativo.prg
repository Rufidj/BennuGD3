// 23-mouse-relativo: relative mouse (aiming with capture). The cursor is trapped in the window and the
// movements are read with mouse_get_motion(&dx, &dy), as in a shooter or a 3D editor.
//
//   SPACE  turns relative mode on / off        ESC  quits
//   mouse_set_relative(1)  captures the mouse and hides the system cursor; mouse_set_relative(0) releases it.
//   mouse_get_motion(&dx, &dy) gives the movement since the last call (call it once per frame).

import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

#define ANCHO 640
#define ALTO  360

global
    int relativo = 1;       // 1: mouse captured
    int dx, dy;             // movement of the last frame
    int mira_x = ANCHO / 2; // accumulated position of the crosshair
    int mira_y = ALTO / 2;

process mira()
begin
    graph = map_new(14, 14);
    map_clear(0, graph, rgba(255, 255, 255, 255));
    loop
        mira_x = clamp(mira_x + dx, 0, ANCHO - 1);
        mira_y = clamp(mira_y + dy, 0, ALTO - 1);
        x = mira_x;
        y = mira_y;
        frame;
    end
end

process main()
private
    int espacio_antes;
begin
    set_mode(ANCHO, ALTO);
    mouse_set_relative(relativo);

    write(0, 10, 10, ALIGN_TOP_LEFT, "dx");  write_var(0, 40, 10, ALIGN_TOP_LEFT, dx);
    write(0, 10, 30, ALIGN_TOP_LEFT, "dy");  write_var(0, 40, 30, ALIGN_TOP_LEFT, dy);
    write(0, 10, 50, ALIGN_TOP_LEFT, "relative");  write_var(0, 100, 50, ALIGN_TOP_LEFT, relativo);
    write(0, ANCHO / 2, ALTO - 20, ALIGN_BOTTOM, "SPACE changes the mode - ESC quits");

    mira();

    while (not key(_ESC) and not wm_info.exit_status)
        mouse_get_motion(&dx, &dy);

        if (key(_SPACE) and not espacio_antes)
            relativo = not relativo;
            mouse_set_relative(relativo);
        end
        espacio_antes = key(_SPACE);

        frame;
    end
end

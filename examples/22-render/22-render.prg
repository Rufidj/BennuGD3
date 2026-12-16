// 22-render: which render backend is in use (Vulkan or OpenGL) and how to force it.
//
//   bgdi 22-render.dcb                          automatic mode: Vulkan and, if it does not start, OpenGL
//   VIDEO_RENDERER=opengl bgdi 22-render.dcb    forces OpenGL from outside (overrides the program)
//   VIDEO_RENDERER=vulkan bgdi 22-render.dcb    forces Vulkan; if it does not exist, no window opens
//
// From the program, the third parameter of set_mode: MODE_VULKAN or MODE_OPENGL (see ELEGIDO below).
// When forced there is no fallback: if the backend does not exist, set_mode returns -1. Only the first set_mode counts.

import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

#define ANCHO 640
#define ALTO  360

// 0 = automatic; MODE_VULKAN or MODE_OPENGL to force
#define ELEGIDO 0

process cuadrado()
begin
    graph = map_new(80, 80);
    map_clear(0, graph, rgba(255, 140, 0, 255));
    x = ANCHO / 2;
    y = 250;
    loop
        angle += 2000;
        frame;
    end
end

process main()
begin
    if (set_mode(ANCHO, ALTO, ELEGIDO) < 0)
        say("Could not open the requested backend");
        return;
    end

    // get_renderer() returns "vulkan", "opengl", or "" if there is no window yet
    write(0, ANCHO / 2, 40, ALIGN_TOP, "Render backend: " + get_renderer());
    write(0, ANCHO / 2, 70, ALIGN_TOP, "Force: VIDEO_RENDERER=vulkan|opengl|auto");
    write(0, ANCHO / 2, 90, ALIGN_TOP, "or set_mode(w, h, MODE_VULKAN / MODE_OPENGL)");
    write(0, ANCHO / 2 - 20, 130, ALIGN_TOP_RIGHT, "FPS");
    write_var(0, ANCHO / 2 - 10, 130, ALIGN_TOP_LEFT, frame_info.fps);
    write(0, ANCHO / 2, ALTO - 20, ALIGN_BOTTOM, "ESC quits");

    cuadrado();

    while (not key(_ESC) and not wm_info.exit_status)
        frame;
    end
end

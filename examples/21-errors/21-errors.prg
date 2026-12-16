import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

// Runtime errors without the program closing.
//   1 / X         division by zero: the process shows the error and GOES ON at the next statement (on error goto + ignore)
//   2 / O         division by zero: the process shows the error and ENDS (onerror + terminate)
//   3 / SQUARE    use a process that does not exist: it also ENDS
//   ESC / OPTIONS quit
// An error with no handler closes the program. Writing through a null pointer is not a catchable error: it is a crash.

global
    string aviso = "No error yet";
    string despues;
    int vivos, fotogramas;
    int antes[2];
end

local
    int dato;
end

process sigue()
private
    int cero, r;
begin
    vivos++;
    on error goto fallo;
    r = 100 / cero;
    // ignore comes back here
    despues = "The process kept working and now ends fine";
    frame(6000);
    vivos--;
    return;
fallo:
    aviso = "Error " + error_code() + ": " + trim(error_message());
    ignore;
end

process termina()
private
    int cero, r;
begin
    vivos++;
    r = 100 / cero;
    despues = "THIS IS NOT SHOWN";
onerror:
    aviso = "Error " + error_code() + ": " + trim(error_message());
    despues = "The process ended; the program goes on";
    vivos--;
    terminate;
end

process fantasma()
private
    int r, nadie = 12345;
begin
    vivos++;
    r = nadie.dato;
    despues = "THIS IS NOT SHOWN";
onerror:
    aviso = "Error " + error_code() + ": " + trim(error_message());
    despues = "The process ended; the program goes on";
    vivos--;
    terminate;
end

// always spinning: shows that the program did not stop
process testigo()
begin
    graph = map_new(80, 80);
    map_clear(0, graph, rgba(0, 200, 120, 255));
    x = 640; y = 560;
    loop
        angle += 3000;
        fotogramas++;
        frame;
    end
end

// 1 only on the frame where it is pressed
function int pulsado(int n, int boton, int tecla)
private
    int ahora, r;
begin
    ahora = joy_getbutton(0, boton) or key(tecla);
    r = ahora and !antes[n];
    antes[n] = ahora;
    return r;
end

process main()
begin
    set_mode(1280, 720);
    write(0, 640, 100, 4, "1 / X: error and the process goes on");
    write(0, 640, 130, 4, "2 / O: error and the process ends");
    write(0, 640, 160, 4, "3 / SQUARE: nonexistent process");
    write(0, 640, 190, 4, "ESC / OPTIONS: quit");
    write_var(0, 640, 320, 4, aviso);
    write_var(0, 640, 360, 4, despues);
    write(0, 540, 430, 0, "processes running:");  write_var(0, 760, 430, 0, vivos);
    write(0, 540, 460, 0, "frames:");          write_var(0, 760, 460, 0, fotogramas);
    testigo();

    while (!key(_ESC) and !joy_getbutton(0, JOY_BUTTON_START) and !wm_info.exit_status)
        if (pulsado(0, JOY_BUTTON_A, _1)) despues = ""; sigue(); end
        if (pulsado(1, JOY_BUTTON_B, _2)) despues = ""; termina(); end
        if (pulsado(2, JOY_BUTTON_X, _3)) despues = ""; fantasma(); end
        frame;
    end
    exit();
end

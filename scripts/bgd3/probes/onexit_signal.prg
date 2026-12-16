import "libmod_misc";
import "libmod_gfx";

global
    int veces;
end

process hijo()
begin
    graph = map_new(10, 10); map_clear(0, graph, rgba(255,0,0,255));
    x = 20; y = 20;
    frame;
onexit
    veces++;
    say("onexit entra, vez " + veces);
    frame;
    say("onexit sigue tras frame (vez " + veces + ")");
    frame;
    say("onexit termina");
end

process main()
private
    int i, p;
begin
    set_mode(64, 64);
    p = hijo();
    for (i = 0; i < 8; i++)
        say("-- main " + i + " exists=" + exists(p) + " por_tipo=" + (get_id(type hijo) != 0));
        if (i == 2) say("main envia s_kill durante onexit"); signal(p, s_kill); end
        frame;
    end
    exit();
end

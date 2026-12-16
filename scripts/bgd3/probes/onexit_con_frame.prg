import "libmod_misc";

process hijo()
begin
    say("hijo: cuerpo");
    frame;
onexit
    say("hijo: onexit antes de frame");
    frame;
    say("hijo: onexit despues de frame");
end

process main()
private
    int i, p;
begin
    p = hijo();
    for (i = 0; i < 4; i++)
        say("main: frame " + i + " hijo existe=" + exists(p));
        frame;
    end
    exit();
end

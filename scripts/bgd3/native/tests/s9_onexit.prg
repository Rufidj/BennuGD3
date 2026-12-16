import "libmod_misc";

process hijo( int n )
begin
    say("hijo " + n + " empieza");
    frame;
    say("hijo " + n + " sigue");
    frame;
    say("hijo " + n + " termina");
onexit
    say("onexit de hijo " + n);
end

process otro()
begin
    loop frame; end
onexit
    say("onexit de otro (matado)");
end

process main()
private int o;
begin
    hijo(1);
    o = otro();
    frame;
    frame;
    signal( o, s_kill );
    frame;
    say("main fin");
end

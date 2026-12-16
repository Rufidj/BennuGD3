import "libmod_misc";

global
    int total;
end

local
    int xx = 7;
end

process contador( int inicio, int paso )
private
    int i;
begin
    for (i = 0; i < 3; i++)
        total = total + inicio + paso * i;
        say("contador " + inicio + " i=" + i + " x=" + xx);
        xx = xx + 10;
        frame;
    end
end

process main()
private
    int k;
    int hijo;
begin
    hijo = contador(100, 5);
    say("hijo creado, x remoto=" + hijo.xx);
    for (k = 0; k < 4; k++)
        say("main k=" + k + " total=" + total);
        frame;
    end
    say("fin total=" + total);
end

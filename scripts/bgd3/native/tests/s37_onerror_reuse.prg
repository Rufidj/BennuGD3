// ONERROR en procesos nacidos en la memoria de otros ya muertos: cada uno tiene que instalar SU handler (en nativo heredaba los restos y
// el error salia como fatal, o saltaba a la etiqueta de otro proceso).
import "libmod_misc";

global
    int atendidos;
end

process sigue()
private int a = 0; int v;
begin
    on error goto h;
    v = 10 / a;
    atendidos++;
    return;
h:
    ignore;
end

process termina()
private int a = 0; int v;
begin
    v = 10 / a;
    say("termina: NO debe verse");
onerror:
    atendidos++;
    terminate;
end

process fantasma()
private int v; int p = 12345;
begin
    v = p.id;
    say("fantasma: NO debe verse");
onerror:
    atendidos++;
    terminate;
end

process main()
private int i;
begin
    for (i = 0; i < 60; i++)
        switch (i % 3)
            case 0: sigue(); end
            case 1: termina(); end
            case 2: fantasma(); end
        end
        if (i % 5 == 0) frame; end
    end
    say("main: atendidos=" + atendidos);
end

// EXEC con espera (codigo de salida), sin espera (pid), argumentos y programa inexistente.
import "libmod_misc";

process main()
private
    string args[3]; int r;
begin
    args[0] = "-c"; args[1] = "exit 7"; args[2] = "x";
    r = exec(_P_WAIT, "sh", 2, &args);
    say("exit 7 -> " + r);
    args[1] = "test \"$0\" = \"hola\" && exit 0 || exit 3"; args[2] = "hola";
    r = exec(_P_WAIT, "sh", 3, &args);
    say("argumento -> " + r);
    r = exec(_P_WAIT, "s22_no_existe_este_programa", 0, &args);
    say("inexistente -> " + r);
    args[1] = "exit 0";
    r = exec(_P_NOWAIT, "sh", 2, &args);
    say("nowait pid>0 -> " + (r > 0));
    for (r = 0; r < 300; r++)
        args[1] = "exit 1"; exec(_P_WAIT, "sh", 2, &args);
    end
    say("fin");
end

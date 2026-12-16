// Error de ejecucion que sale de una funcion de modulo (bgc_rt_error_raise): lo trata ONERROR igual que una division por cero.
import "libmod_misc";
import "libmod_example";

process con_handler()
private int v = 1;
begin
    on error goto h;
    say("antes");
    v = example_fail( 7 );
    say("despues: v=" + v);
    return;
h:
    say("handler: code=" + error_code() + " ERR_OTHER=" + ERR_OTHER + " msg=" + error_message());
    ignore;
end

process con_onerror()
begin
    say("onerror: antes");
    example_fail( 3 );
    say("onerror: no se llega");
onerror:
    say("onerror: code=" + error_code());
    terminate;
end

process main()
begin
    con_handler();
    frame;
    con_onerror();
    frame;
    frame;
    say("main sigue vivo");
    example_fail( 9 );                 // sin handler: fatal
    say("main: no se llega");
end

import "libmod_misc";
local
    int lv = 3;
end

process w_goto()
private int a = 0; int v = 5;
begin
    on error goto h;
    v = 10 / a;
    say("w_goto: siguiente sentencia, v=" + v);
    return;
h:
    say("w_goto: handler code=" + error_code() + " (div0=" + ERR_DIV_ZERO + ")");
    ignore;
end

process w_ignore()
private int a = 0; int v = 7;
begin
    on error ignore;
    v = 10 / a;
    say("w_ignore: v=" + v);
    v = 20 / a; say("w_ignore: segunda sentencia");
    say("w_ignore: fin");
end

process w_static()
private int v = 1; int p = 12345;
begin
    v = p.lv;
    say("w_static: no se llega");
onerror:
    say("w_static: onerror code=" + error_code());
    if (error_code() == ERR_NO_PROCESS) say("w_static: proceso inexistente"); end
    terminate;
onexit:
    say("w_static: onexit");
end

process w_default()
private int a = 0;
begin
    on error ignore;
    on error default;
    say("w_default: antes");
    a = 1 / a;
    say("w_default: NO debe verse");
end

process w_call()
private int a = 0; int n = 0;
begin
    on error goto h;
    n = 5 / a;
    say("w_call: n=" + n);
    return;
h:
    call report;
    ignore;
report:
    say("w_call: report en subrutina, code=" + error_code());
    return;
end

process main()
begin
    w_goto();
    w_ignore();
    w_static();
    w_call();
    w_default();
    say("main: no deberia llegar (w_default es fatal)");
end

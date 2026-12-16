// SIGNAL, SIGNAL_ACTION, GET_ID, EXIST, GET_STATUS, GET_TYPE, PAUSE_ALL..., LET_ME_ALONE de libmod_misc (-> bgc_signal... del core)
import "mod_misc";

global
    int ids[9];
    int cuenta[9];

process hijo(int n)
begin
    cuenta[n] = 0;
    loop cuenta[n]++; frame; end
end

process padre(int n)
begin
    ids[n + 1] = hijo(n + 1);
    ids[n + 2] = hijo(n + 2);
    cuenta[n] = 0;
    loop cuenta[n]++; frame; end
end

process ignorante()
begin
    signal_action(s_kill, s_ign);
    cuenta[8] = 0;
    loop cuenta[8]++; frame; end
end

function estado(string etq)
private int i; string s;
begin
    s = etq + ":";
    for (i = 1; i <= 6; i++) s += " " + get_status(ids[i]); end
    say(s + " | " + cuenta[1] + "," + cuenta[2] + "," + cuenta[3] + "," + cuenta[4] + "," + cuenta[5] + "," + cuenta[6]);
end

process main()
private int xid, n, t; int i;
begin
    ids[1] = padre(1);
    ids[4] = padre(4);
    frame; frame;
    estado("inicio");
    say("exists " + exists(ids[1]) + " " + exists(ids[5]) + " " + exists(type hijo) + " " + exists(type main) + " " + exists(0) + " " + exists(99999999));
    say("type " + get_type(ids[1]) + " " + (get_type(ids[2]) == get_type(ids[3])) + " " + get_type(0) + " " + get_type(1234567));
    say("status0 " + get_status(0) + " " + get_status(1234567));

    say("sig sleep " + signal(ids[1], s_sleep)); frame; estado("sleep padre1");
    say("sig wakeup " + signal(ids[1], s_wakeup)); frame; estado("wakeup");
    say("sig freeze tree " + signal(ids[1], s_freeze_tree)); frame; estado("freeze tree");
    say("sig wakeup tree " + signal(ids[1], s_wakeup_tree)); frame; estado("wakeup tree");
    say("sig sleep type hijo " + signal(type hijo, s_sleep)); frame; estado("sleep tipo");
    say("sig wakeup all " + signal(all_process, s_wakeup)); frame; estado("wakeup all");
    say("sig inexistente " + signal(88888888, s_kill) + " " + signal(ids[1], 77));

    n = ignorante();
    frame;
    say("ignora kill " + signal(n, s_kill) + " " + exists(n)); frame; say("tras kill " + exists(n));
    say("kill force " + signal(n, s_kill_force)); frame; say("tras force " + exists(n));

    n = ignorante();
    frame;
    signal_action(s_freeze, s_ign);
    say("yo ignoro freeze " + signal(id, s_freeze) + " " + get_status(id));
    signal_action(s_freeze, s_dfl);
    signal_action(all_process, s_sleep, s_ign);
    say("action all " + get_status(n));
    signal_action(type ignorante, s_kill_tree, s_ign);
    signal_action(n, s_wakeup, s_ign);
    say("kill tree a ignorante " + signal(type ignorante, s_kill_tree) + " " + exists(n));
    signal_action(all_process, s_sleep, s_dfl);
    signal_action(all_process, s_kill_tree, s_dfl);
    signal_action(type ignorante, s_kill, s_dfl);
    signal(type ignorante, s_kill);
    frame;

    say("get_id cuenta");
    t = 0;
    while (xid = get_id(type hijo)) t++; say(" hijo " + xid); end
    say(" total hijos " + t);
    t = 0; while (xid = get_id(0)) t++; end
    say(" total todos " + t);
    say(" otra vez " + get_id(0));
    frame;
    t = 0; while (xid = get_id(0)) t++; end
    say(" total tras frame " + t);

    say("pause " + (get_status(ids[1]) & 16384));
    signal(ids[1], s_sleep);
    frame;
    signal(type padre, s_kill_tree);
    frame;
    say("tras kill tree " + exists(type padre) + " " + exists(type hijo));

    ids[1] = padre(1); ids[4] = padre(4); frame;
    say("let_me_alone");
    let_me_alone();
    frame;
    say("solos " + exists(type padre) + " " + exists(type hijo) + " " + exists(id));
end

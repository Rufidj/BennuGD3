// RAND, memoria, tiempo y datos del sistema de libmod_misc (-> bgdcore/util.h, timer.h, timefmt.h, paths.h)
import "mod_misc";
process main()
private
    dword pointer d; word pointer w; qword pointer q; int i; int t0;
begin
    rand_seed(7);
    say("rand " + rand(1, 100) + " " + rand(1, 100) + " " + rand(1, 100) + " " + rand(-5, 5) + " " + rand(10, 1));
    rand_seed(7);
    say("rand otra vez " + rand(1, 100) + " " + rand(0, 1000000000));

    d = alloc(40); memsetd(d, 16909060, 10);   say("memset32 " + d[0] + " " + d[9]);
    w = alloc(20); memsetw(w, 513, 10);        say("memset16 " + w[0] + " " + w[9]);
    q = alloc(80); memseti(q, 5000000000, 10); say("memset64 " + q[0] + " " + q[9]);
    memset(d, 7, 40);                           say("memset " + d[0]);
    free(d); free(w); free(q);
    say("memoria " + (memory_free() > 0) + " " + (memory_total() > memory_free()) + " " + (memory_total() > 1000000));

    say("ftime " + ftime("%Y-%m-%d %H:%M:%S", 86400 * 365 + 3661));
    say("ftime2 " + ftime("%A %B %d %j %y|%e|%%", 1000000000));
    say("ftime vacio [" + ftime("", 0) + "]");
    say("time " + (time() > 1700000000));
    say("get_timer " + (get_timer() >= 0));

    timer[1] = 1000;
    timer[2] = 0;
    t0 = get_timer();
    while (get_timer() < t0 + 60) frame; end
    say("timer " + (timer[1] >= 1005) + " " + (timer[1] < 1100) + " " + (timer[2] >= 5) + " " + (timer[2] < 100) + " " + (timer[0] >= 5));
    timer[3] = 50;
    frame;
    say("timer escrito " + (timer[3] >= 50) + " " + (timer[3] < 60));

    say("base " + (len(get_base_path()) > 0));
    say("language [" + get_pref_language() + "]");
    say("getenv [" + getenv("BGD3_NO_EXISTE") + "]");
end

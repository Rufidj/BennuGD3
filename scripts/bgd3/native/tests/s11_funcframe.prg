import "libmod_misc";
global int ticks = 0;
process tick()
begin
    loop ticks++; frame; end
end
function int waits(int n)
private int i;
begin
    for (i = 0; i < n; i++) frame; end
    return n * 10 + ticks;
end
function int noframe(int a)
begin
    return a + 1;
end
process main()
private int r; int q;
begin
    tick();
    r = 100 + waits(3) + noframe(5);
    say("r=" + r + " ticks=" + ticks);
    q = waits(2) * 2 + waits(1);
    say("q=" + q + " ticks=" + ticks);
    say("done");
end

import "libmod_misc";

global
    int a = -5;
    int b = 0;
    int c = 9223372036854775807;
    int d;
end

process main()
begin
    d = -c - 1;
    say("a=" + a + " b=" + b + " c=" + c + " d=" + d);
end

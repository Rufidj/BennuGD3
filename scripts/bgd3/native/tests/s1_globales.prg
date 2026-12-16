import "libmod_gfx";
import "libmod_misc";

global
    int a = 3;
    int b;
end

process main()
begin
    // suma
    b = a + 4;
    while (a > 0)
        a = a - 1;
    end
    say("b=" + b);
end

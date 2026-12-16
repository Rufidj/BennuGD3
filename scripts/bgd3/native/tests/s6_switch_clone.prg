import "libmod_misc";

global
    int total;
end

process main()
private
    int k;
    int v;
begin
    for (k = 0; k < 4; k++)
        switch (k)
            case 0: say("cero"); frame; say("tras frame"); end
            case 1..2: say("uno o dos " + k); end
            default: say("otro " + k); end
        end
        frame;
    end
    clone
        say("soy el clon, k=" + k + " v=" + v);
        total = total + 100;
        frame;
        say("clon fin");
    end
    v = 9;
    say("original v=" + v);
    frame;
    say("total=" + total);
end

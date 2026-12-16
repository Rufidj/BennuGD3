import "libmod_misc";

global
    float f = 1.5;
    double dd = 2.25;
    byte b = 250;
    word w = 65530;
    int32 i32 = -7;
    unsigned int u = 5;
    int x;
    int arr[4] = 10, 20, 30, 40;
end

process main()
private
    int i;
    float pf = 0.5;
begin
    f = f * 3 + pf;
    dd = dd / 4 - 1;
    say("f=" + f + " dd=" + dd);
    b = b + 10;
    w += 10;
    i32 = i32 * 3 % 5;
    x = (b << 3) | (w >> 2) ^ 5 & 12;
    say("b=" + b + " w=" + w + " i32=" + i32 + " x=" + x);
    x = -x;
    x -= 3;
    x *= 2;
    x /= 5;
    x %= 7;
    say("x=" + x + " u=" + u + " " + (u - 6) + " " + (!x) + " " + (~x));
    for (i = 0; i < 4; i++)
        arr[i] = arr[i] + i;
        x += arr[i];
    end
    say("arr " + arr[0] + " " + arr[1] + " " + arr[2] + " " + arr[3] + " x=" + x);
    if (f > 5.0 && dd < 0)
        say("cmp float ok");
    end
    if (f == 5.0 || x != 3 || i32 >= 0 || b <= 3 ^^ i == 4)
        say("cmp mix ok");
    end
    x = (int) dd;
    say("cast " + x + " " + (float) 7 / 2 + " " + 7 / 2 + " " + dd * 2);
end

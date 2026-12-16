import "libmod_misc";

type pair
    string a;
    string b;
    int n;
end

global
    string gs = "global";
    string garr[3];
    pair gp;
    int rounds = 20000;
end

function string tag(int n)
begin
    return "t" + n;
end

process child(string name, int n)
private string loc;
begin
    loc = name + ":" + n;
    frame;
    if (n == 3) say("child " + loc); end
end

process main()
private
    int i;
    string s;
    string t;
    string arr[4];
    pair p1, p2;
    int acc = 0;
    int lens = 0;
begin
    for (i = 0; i < rounds; i++)
        s = "";
        s += "ab";
        s += i;
        t = s + "-" + i + "-" + (i * 2) + "-" + (i / 3.0);
        lens += len(t);
        arr[i % 4] = t;
        arr[(i + 1) % 4] = arr[i % 4];
        p1.a = t; p1.b = tag(i);
        p2 = p1;
        gp = p2;
        garr[i % 3] = substr(t, 1, 5);
        if (ucase(garr[i % 3]) == "B1-") acc++; end
        switch (s)
            case "ab1": acc += 2; end
            case "ab2", "ab3": acc += 3; end
            default: acc += 0; end
        end
        if (t > s) acc++; end
        if (i % 1000 == 0) child("c", i % 5); end
        if (i % 5000 == 0) frame; end
    end
    gs = gs + "!";
    say("acc=" + acc + " lens=" + lens);
    say(gs + " " + p2.a + " " + gp.b + " " + arr[0] + " " + garr[1]);
    child("z", 3);
    frame;
    frame;
end

import "libmod_misc";

global
    string g = "global";
    string names[2] = "uno", "dos";
end

process hijo(string s, int n)
private
    string local_s = "priv";
begin
    say("hijo " + s + " " + n + " " + local_s + " " + g);
    local_s = local_s + "-" + s;
    say(local_s);
    frame;
    say("hijo2 " + local_s);
end

process main()
private
    string a = "abc";
    string b;
    int i;
begin
    b = a + "def";
    b += "!";
    say(b + " " + a);
    if (a == "abc" && b != a && a < b && "zzz" > a)
        say("cmp str ok");
    end
    for (i = 0; i < 2; i++)
        say(names[i] + i);
    end
    hijo("param", 3);
    g = "cambiado";
    frame;
    say(g + " " + 1.5 + " " + (2.0 * 3));
end

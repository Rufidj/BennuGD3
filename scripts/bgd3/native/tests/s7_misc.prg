import "libmod_misc";

global
    double d = -2.5;
    string s = "Hola Mundo";
end

process main()
private
    int i;
begin
    say("abs " + abs(d) + " " + abs(-3));
    say("pow " + pow(2, 10) + " sqrt " + sqrt(16.0) + " " + fmod(7.5, 2));
    say("len " + len(s) + " upper " + ucase(s) + " lower " + lcase(s));
    say("find " + find(s, "Mundo") + " " + find(s, "zz") + " chr " + chr(65) + " asc " + asc("a"));
    say("substr " + substr(s, 2, 4) + " " + substr(s, 5));
    say("atoi " + atoi("123") + " " + (atoi("12") + 1) + " atof " + atof("1.5"));
    say("clamp " + clamp(15, 0, 10) + " " + clamp(-3.5, 0.0, 1.0));
    say("rand " + (rand(0, 0) >= 0) + " min " + min(3, 9) + " max " + max(3, 9));
end

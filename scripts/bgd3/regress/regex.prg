// REGEX, REGEX_REPLACE, SPLIT y JOIN (libmod_misc -> bgc_regex_* de libbgdcore). Sintaxis de BGD2: los grupos son ( ); en REGEX() + y ? son literales y el operador es \\+
import "mod_misc";
process main()
private string parts[7]; int n;
begin
    say("A " + regex_replace("a(b)c", "[\\1]", "xabcx abc"));
    say("B " + regex_replace("b+", "-", "abbbcbd"));
    say("C " + regex("(b\\+)(c)", "aabbbcd") + " r0=" + regex_reg[0] + " r1=" + regex_reg[1] + " r2=" + regex_reg[2]);
    say("D " + regex("B\\+", "aabbbcd") + " [" + regex_reg[0] + "]");
    say("E " + regex("zzz", "aabbbcd"));
    say("E2 " + regex("a+", "xa+y") + " " + regex("a+", "aaa"));
    n = split(",", "a,b,,c", &parts, 7);
    say("F " + n + " [" + parts[0] + "][" + parts[1] + "][" + parts[2] + "][" + parts[3] + "]");
    n = split("x*", "abc", &parts, 7);
    say("G " + n + " [" + parts[0] + "][" + parts[1] + "][" + parts[2] + "]");
    n = split(",", "a,b,c,d", &parts, 2);
    say("G2 " + n + " [" + parts[0] + "][" + parts[1] + "]");
    say("H " + join("-", &parts, 2));
    say("I " + regex_replace("(", "x", "abc"));
    say("J " + regex_replace("a|b", "<\\0>", "cab"));
    say("K " + regex_replace("(a)(b)?", "\\2\\1", "ab a"));
    say("L " + regex("^$", ""));
    say("M " + regex_replace("", "-", "abc"));
    say("N " + regex_replace("(.)(.)", "\\2\\1", "abcdef"));
    say("O " + regex_reg[1]);
end

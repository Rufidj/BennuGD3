// REGEX, REGEX_REPLACE, SPLIT y JOIN con regex_reg[] (globales del DCB): misma salida en bgdi y nativo, sin fugas.
import "libmod_misc";

process main()
private
    string parts[7]; int n; int i; string r; int acc;
begin
    say("regex=" + regex("(a+)(b*)", "xxaaabbyy") + " [" + regex_reg[0] + "] [" + regex_reg[1] + "] [" + regex_reg[2] + "]");
    say("sin coincidencia=" + regex("^zzz", "abc") + " reg0 se mantiene=[" + regex_reg[0] + "]");
    say("replace=[" + regex_replace("o", "0", "hola mundo") + "] reg0=[" + regex_reg[0] + "]");
    say("replace sin coincidencia=[" + regex_replace("q", "0", "hola") + "]");
    n = split("[,;]+", "uno,dos;;tres,,cuatro", &parts, 7);
    say("split n=" + n);
    for (i = 0; i < n; i++) say("  parts[" + i + "]=" + parts[i]); end
    say("split limite=" + split(",", "a,b,c,d", &parts, 2) + " " + parts[0] + "|" + parts[1]);
    say("join=[" + join("-", &parts, 2) + "] vacio=[" + join("-", &parts, 0) + "]");
    for (i = 0; i < 20000; i++)
        regex("([a-z]+)([0-9]+)", "abc" + i);
        r = regex_replace("[0-9]", "#", "x" + i + "y");
        n = split("[,]", "a,b," + i, &parts, 7);
        r += join("+", &parts, 3);
        acc += len(r) + len(regex_reg[2]);
    end
    say("acc=" + acc);
end

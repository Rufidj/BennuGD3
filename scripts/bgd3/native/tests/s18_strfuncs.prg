// Funciones de cadena/fichero de libmod_misc con plantilla directa y firma C: misma salida en bgdi y en nativo, sin fugas de cadenas.
import "libmod_misc";

process main()
private
    string s = "  Hola Mundo, hola  ";
    string t; string tok; int i; int f; int n;
begin
    say("[" + ucase(s) + "] [" + lcase(s) + "] [" + trim(s) + "]");
    say("substr: " + substr(s, 2, 4) + "|" + substr(s, 2) + "|" + substr(s, -5, 3) + "|" + substr(s, 2, -3) + "|" + substr("", 0, 2));
    say("pad: [" + lpad("ab", 6) + "] [" + rpad("ab", 6) + "] [" + lpad("abcdef", 3) + "]");
    say("itoa: " + itoa(0) + " " + itoa(-1234567) + " " + itoa(9000000000));
    say("ftoa: " + ftoa(3.5) + " " + ftoa(-0.125) + " " + ftoa(100.0) + " " + ftoa(0.0));
    say("atof: " + (atof("3.25") * 2) + " " + atof("") + " " + atof("-1e2"));
    say("asc/chr: " + asc("A") + " " + asc("") + " " + chr(66) + chr(67) + " " + asc(chr(200)));
    say("strrev: " + strrev("abcdef") + " " + strrev("") + " " + strrev("x"));
    say("format: " + format(1234567) + " " + format(1234.5678) + " " + format(1234.5678, 2) + " " + format(-9876543.21, 1) + " " + format(5));
    say("getenv: [" + getenv("S18_NO_EXISTE") + "] ok=" + (len(getenv("PATH")) > 0));
    say("ftime: " + ftime("%Y-%m-%d", 0) + " " + ftime("%H:%M", 3600 * 5 + 60 * 7));
    say("base_path>0=" + (len(get_base_path()) > 0) + " pref_lang>=0=" + (len(get_pref_language()) >= 0));
    // strtok en bucle
    t = "uno,dos;;tres,cuatro";
    tok = strtok(t, ",;");
    while (tok != "")
        say("tok=" + tok);
        tok = strtok("", ",;");
    end
    // ficheros: fopen/fputs/fgets/file
    f = fopen("s18_tmp.txt", O_WRITE);
    fputs(f, "primera linea");
    fputs(f, "segunda");
    fclose(f);
    say("file=[" + file("s18_tmp.txt") + "]");
    f = fopen("s18_tmp.txt", O_READ);
    say("fgets=[" + fgets(f) + "] [" + fgets(f) + "] [" + fgets(f) + "]");
    fclose(f);
    say("fopen modo invalido=" + fopen("s18_tmp.txt", 99) + " no existe=" + fopen("s18_noexiste.txt", O_READ));
    say("file inexistente=[" + file("s18_noexiste.txt") + "]");
    fremove("s18_tmp.txt");
    // muchas vueltas: sin fugas
    for (i = 0; i < 20000; i++)
        t = ucase(substr("abcdefghij", i % 5, 4)) + lpad(itoa(i), 8) + chr(65 + i % 26) + format(i * 1.5, 1) + strrev(ftoa(i / 4.0));
        n += len(t);
    end
    say("n=" + n);
    say_fast("fin");
    exit("adios", 0);
end

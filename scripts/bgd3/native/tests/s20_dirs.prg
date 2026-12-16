// GLOB, DIROPEN/DIRREAD/DIRCLOSE y la estructura fileinfo (la rellena el modulo en DCB y un helper en nativo).
import "libmod_misc";

process main()
private
    int f; int d; string s; int n; int dirs; int tot;
begin
    mkdir("s20_d"); mkdir("s20_d/sub");
    f = fopen("s20_d/a.txt", O_WRITE); fputs(f, "1234567890"); fclose(f);
    f = fopen("s20_d/b.txt", O_WRITE); fputs(f, "x"); fclose(f);
    // GLOB: una vez por coincidencia, hasta que devuelve ""
    s = glob("s20_d/*.txt");
    while (s != "")
        say("glob: " + s + " dir=" + fileinfo.directory + " size=" + fileinfo.size + " hidden=" + fileinfo.hidden + " ro=" + fileinfo.readonly + " fechas=" + (len(fileinfo.modified) > 0) + (len(fileinfo.accessed) > 0) + (len(fileinfo.statechg) > 0));
        say("      path termina en s20_d/: " + (find(fileinfo.path, "s20_d/") > 0) + " name=" + fileinfo.name);
        s = glob("s20_d/*.txt");
    end
    say("glob sin coincidencias=[" + glob("s20_d/*.zzz") + "]");
    // DIROPEN / DIRREAD
    d = diropen("s20_d/*");
    say("diropen>0=" + (d != 0));
    s = dirread(d);
    while (s != "")
        n++;
        if (fileinfo.directory) dirs++; else tot += fileinfo.size; end
        s = dirread(d);
    end
    say("entradas=" + n + " (incluye . y ..) directorios=" + dirs + " bytes=" + tot);
    dirclose(d);
    say("diropen inexistente=" + diropen("s20_nada/*"));
    fremove("s20_d/a.txt"); fremove("s20_d/b.txt"); rmdir("s20_d/sub"); rmdir("s20_d");
    // muchas vueltas: las cadenas de fileinfo no se acumulan
    mkdir("s20_d"); f = fopen("s20_d/z.txt", O_WRITE); fclose(f);
    for (n = 0; n < 5000; n++)
        d = diropen("s20_d/*"); s = dirread(d); s = dirread(d); dirclose(d);
    end
    say("fin " + s);
    fremove("s20_d/z.txt"); rmdir("s20_d");
end

import "libmod_misc";

process main()
private
    int f; int r; int l; int i;
    byte pointer p; byte pointer q;
    string s = "Hola Mundo hola";
begin
    // directorios y ficheros
    say("mkdir=" + mkdir("s16_d"));
    f = fopen("s16_d/a.txt", O_WRITE);
    fputs(f, "linea uno");
    fputs(f, "linea dos");
    say("fflush=" + fflush(f));
    fclose(f);
    say("fexists=" + fexists("s16_d/a.txt") + " noexiste=" + fexists("s16_d/zz.txt"));
    f = fopen("s16_d/a.txt", O_READ);
    say("flength=" + flength(f) + " ftell=" + ftell(f) + " feof=" + feof(f));
    say("fseek=" + fseek(f, 5, SEEK_SET) + " ftell=" + ftell(f));
    frewind(f);
    say("ftell tras rewind=" + ftell(f));
    fseek(f, 0, SEEK_END);
    say("ftell final=" + ftell(f));
    fclose(f);
    say("fmove=" + fmove("s16_d/a.txt", "s16_d/b.txt") + " " + fexists("s16_d/a.txt") + fexists("s16_d/b.txt"));
    say("fremove=" + fremove("s16_d/b.txt") + " " + fexists("s16_d/b.txt"));
    say("rmdir=" + rmdir("s16_d"));

    // cadenas
    say("strlen=" + strlen(s) + " len=" + len(s) + " vacia=" + len(""));
    say("casecmp=" + strcasecmp("ABC", "abc") + " " + strcasecmp("abc", "abd"));
    say("find=" + find(s, "ola") + " " + find(s, "ola", 3) + " " + find(s, "zzz"));
    say("rfind=" + rfind(s, "ola") + " " + rfind(s, "ola", 10) + " " + rfind(s, "zzz"));
    say("atoi=" + atoi("1234") + " " + atoi("-56abc") + " " + atoi(""));

    // memoria
    p = alloc(32); q = alloc(32);
    memset(p, 65, 16); memset(q, 65, 16);
    say("memcmp igual=" + memcmp(p, q, 16));
    memsetw(q, 300, 4); say("memcmp tras setw distinto=" + (memcmp(p, q, 16) != 0));
    memcopy(q, p, 16); say("memcmp tras copy=" + memcmp(p, q, 16));
    memset(p + 16, 7, 8); memmove(p + 4, p + 16, 4);
    say("byte[4]=" + p[4] + " byte[0]=" + p[0] + " byte[16]=" + p[16]);
    memsetd(q, 1000, 2); memseti(q, 5, 2);
    free(p); free(q);

    // listas
    l = list_create();
    say("size0=" + list_size(l));
    list_insertitem(l, 11); list_insertitem(l, 22);
    say("size2=" + list_size(l));
    list_free(l);

    // varios
    say("time>0=" + (time() > 0));
    rand_seed(5); i = rand(1, 1000); rand_seed(5); say("rand reproducible=" + (i == rand(1, 1000)));
    say("exists=" + exists(father) + " " + exists(0));
end

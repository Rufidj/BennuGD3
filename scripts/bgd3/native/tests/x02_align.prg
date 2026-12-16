import "libmod_misc";
type Reg
    byte a;
    string nombre;
    word w;
    string otro;
    double d;
    int pointer p;
end
global
    Reg r;
    Reg lista[3];
    struct mxs
        byte b;
        string s;
        byte c;
        string t[2];
    end
end
function string pega(string n, string o, int a, int w)
begin
    return n + "/" + o + "/" + a + "/" + w;
end
process main()
private
    int i;
    Reg loc;
    byte b0;
    string sl;
    string cop;
begin
    r.a = 7; r.nombre = "alfa"; r.w = 9; r.otro = "beta"; r.d = 2.5;
    loc = r;
    lista[1] = r;
    lista[2].nombre = "gamma" + i;
    for (i = 0; i < 3; i++) lista[i].otro = "x" + i; end
    mxs.b = 1; mxs.s = "uno"; mxs.c = 2; mxs.t[0] = "dos"; mxs.t[1] = "tres";
    say(pega(loc.nombre, loc.otro, loc.a, loc.w));
    say(pega(lista[1].nombre, lista[1].otro, lista[1].a, lista[1].w) + " " + lista[2].nombre + " " + lista[0].otro);
    say(mxs.s + mxs.t[0] + mxs.t[1] + mxs.b + mxs.c);
    cop = loc.nombre; sl = cop + loc.otro;
    say(sl + " " + sizeof(Reg) + " " + sizeof(mxs));
    lista[0] = lista[1]; lista[1] = lista[2];
    say(lista[0].nombre + lista[1].nombre);
end

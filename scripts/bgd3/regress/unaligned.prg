// FLOAT y DOUBLE en direcciones no alineadas (campos tras un BYTE, punteros a ellos): todas las operaciones, copias, SORT, SAVE / LOAD.
// En PC solo comprueba los valores; en una PS3 real un acceso directo a cualquiera de estos campos para el programa.
import "mod_misc";
type t_mix
    byte b;
    double d;
    byte c;
    float f;
end
global
    t_mix g[3];
    struct s
        byte b = 1;
        double d = 1.5;
        float f = 2.5;
        t_mix m;
        double dv[2] = 3.5, 2.5, 1.5;
        byte x;
        float fv[2] = 6.5, 5.5, 4.5;
    end
    struct dk[3]
        byte n;
        double k;
    end
    struct fk[3]
        byte n;
        float k;
    end
end
local
    struct l
        byte b;
        double d = 10.5;
        float f = 20.5;
    end
end
process main()
private
    struct p
        byte b;
        double d;
        float f;
    end
    double pointer pd; float pointer pf; double d; float f; int i;
begin
    p.d = 1.25; p.f = 2.25;
    p.d += 2; p.f += 2; say("add " + p.d + " " + p.f);
    p.d -= 0.5; p.f -= 0.5; say("sub " + p.d + " " + p.f);
    p.d *= 3; p.f *= 3; say("mul " + p.d + " " + p.f);
    p.d /= 2; p.f /= 2; say("div " + p.d + " " + p.f);
    p.d %= 2.5; p.f %= 2.5; say("mod " + p.d + " " + p.f);
    p.d++; p.f++; ++p.d; ++p.f; say("inc " + p.d + " " + p.f);
    d = p.d++; f = p.f++; say("postinc " + d + " " + f + " " + p.d + " " + p.f);
    d = p.d--; f = p.f--; --p.d; --p.f; say("postdec " + d + " " + f + " " + p.d + " " + p.f);
    d = p.d = 7.5; f = p.f = 8.5; say("let " + d + " " + f + " " + p.d + " " + p.f);
    pd = &s.d; pf = &s.f;
    *pd += 1; *pf *= 2; say("pointer " + *pd + " " + *pf + " " + s.d + " " + s.f);
    (*pd)++; (*pf)--; say("pointer inc " + s.d + " " + s.f);
    pd = &s.dv; pf = &s.fv;
    for (i = 0; i < 3; i++) pd[i] += i; pf[i] -= i; end
    say("arrays " + s.dv[0] + " " + s.dv[1] + " " + s.dv[2] + " " + s.fv[0] + " " + s.fv[1] + " " + s.fv[2]);
    l.d += 0.25; l.f -= 0.25; say("local " + l.d + " " + l.f);
    for (i = 0; i < 4; i++) g[i].b = i; g[i].d = 10.5 - i * 3; g[i].c = 9; g[i].f = i / 2.0; end
    g[2].d /= 4; g[2].f += 0.125; s.m = g[2];
    say("copy " + s.m.b + " " + s.m.d + " " + s.m.c + " " + s.m.f);
    ksort(g, g[0].d); for (i = 0; i < 4; i++) say("ksort d " + g[i].b + " " + g[i].d); end
    ksort(g, g[0].f); for (i = 0; i < 4; i++) say("ksort f " + g[i].b + " " + g[i].f); end
    for (i = 0; i < 4; i++) dk[i].n = i; dk[i].k = 5.5 - i; fk[i].n = i; fk[i].k = (i * 3) % 4 + 0.5; end
    isort(&dk, sizeof(dk[0]), 4, 1, sizeof(double), 1); for (i = 0; i < 4; i++) say("isort d " + dk[i].n + " " + dk[i].k); end
    isort(&fk, sizeof(fk[0]), 4, 1, sizeof(float), 1); for (i = 0; i < 4; i++) say("isort f " + fk[i].n + " " + fk[i].k); end
    save("unaligned.dat", g); for (i = 0; i < 4; i++) g[i].d = 0; g[i].f = 0; end
    load("unaligned.dat", g); for (i = 0; i < 4; i++) say("load " + g[i].d + " " + g[i].f); end
    if (p.d > p.f) say("cmp wrong"); else say("cmp " + (-p.d) + " " + (p.f > p.d)); end
end

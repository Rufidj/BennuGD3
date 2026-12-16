// RANGECHK con todas las combinaciones int/double. "esperado" es el resultado tratando los tres valores como numeros reales.
import "libmod_misc";

function ver(string n, double r, int esperado)
begin
    if (r == esperado) say("OK  " + n + " = " + r); else say("MAL " + n + " = " + r + "  (esperado " + esperado + ")"); end
end

process main()
private
    int iv, ilo, ihi;
    double dv, dlo, dhi;
begin
    ver("literal  int   ,int   ,int    rangechk(11, 0, 10)", rangechk(11, 0, 10), 1);
    iv = 11; ilo = 0; ihi = 10;
    ver("variable int   ,int   ,int   ", rangechk(iv, ilo, ihi), 1);
    ver("literal  int   ,int   ,double rangechk(0, -5, -0.5)", rangechk(0, -5, -0.5), 1);
    iv = 0; ilo = -5; dhi = -0.5;
    ver("variable int   ,int   ,double", rangechk(iv, ilo, dhi), 1);
    ver("literal  int   ,double,int    rangechk(1, 1.5, 10)", rangechk(1, 1.5, 10), -1);
    iv = 1; dlo = 1.5; ihi = 10;
    ver("variable int   ,double,int   ", rangechk(iv, dlo, ihi), -1);
    ver("literal  int   ,double,double rangechk(1, 1.5, 10.0)", rangechk(1, 1.5, 10.0), -1);
    iv = 1; dlo = 1.5; dhi = 10.0;
    ver("variable int   ,double,double", rangechk(iv, dlo, dhi), -1);
    ver("literal  double,int   ,int    rangechk(10.5, 0, 10)", rangechk(10.5, 0, 10), 1);
    dv = 10.5; ilo = 0; ihi = 10;
    ver("variable double,int   ,int   ", rangechk(dv, ilo, ihi), 1);
    ver("literal  double,int   ,double rangechk(0.0, -5, -0.5)", rangechk(0.0, -5, -0.5), 1);
    dv = 0.0; ilo = -5; dhi = -0.5;
    ver("variable double,int   ,double", rangechk(dv, ilo, dhi), 1);
    ver("literal  double,double,int    rangechk(1.0, 1.5, 10)", rangechk(1.0, 1.5, 10), -1);
    dv = 1.0; dlo = 1.5; ihi = 10;
    ver("variable double,double,int   ", rangechk(dv, dlo, ihi), -1);
    ver("literal  double,double,double rangechk(10.5, 0.0, 10.0)", rangechk(10.5, 0.0, 10.0), 1);
    dv = 10.5; dlo = 0.0; dhi = 10.0;
    ver("variable double,double,double", rangechk(dv, dlo, dhi), 1);
    ver("literal  double,double,double rangechk(5.0, 0.0, 10.0)", rangechk(5.0, 0.0, 10.0), 0);
    dv = 5.0; dlo = 0.0; dhi = 10.0;
    ver("variable double,double,double", rangechk(dv, dlo, dhi), 0);
end

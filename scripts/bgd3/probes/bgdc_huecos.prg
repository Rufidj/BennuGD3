// Variables sin valor inicial junto a huecos de alineacion: todas deben empezar en 0 / vacio.
// Compilar con un bgdc que rellene la memoria nueva de los segmentos con 0xAA para detectar huecos que sean variables.
import "mod_misc";

type pt  byte b; int i; end
global byte gb; int gi; char gc[2]; int gi2; double gd; pt gp; string gs; short gsh; int gi3; byte ga[2]; int gi4;
local  byte lb; int li; char lc[2]; double ld; pt lp; string ls;

process main()
private byte b; int i; char c[2]; int i2; double d; pt p; string s; short sh; int i3; byte a[2]; int i4; int medio[4] = 1, 2;
public  byte ub; int ui; char uc[2]; double ud;
begin
    say("global  " + gb + " " + gi + " " + gc[0] + gc[1] + "| " + gi2 + " " + gd + " " + gp.b + " " + gp.i + " " + gs + "| " + gsh + " " + gi3 + " " + ga[0] + " " + gi4);
    say("local   " + lb + " " + li + " " + lc[0] + "| " + ld + " " + lp.b + " " + lp.i + " " + ls + "|");
    say("private " + b + " " + i + " " + c[0] + "| " + i2 + " " + d + " " + p.b + " " + p.i + " " + s + "| " + sh + " " + i3 + " " + a[0] + " " + i4 + " " + medio[2] + " " + medio[3]);
    say("public  " + ub + " " + ui + " " + uc[0] + "| " + ud);
    byte x; int y; char z[2]; int w;
    say("en medio del codigo " + x + " " + y + " " + z[0] + "| " + w);
end

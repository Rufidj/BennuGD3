// DCB-NEEDS: libbggfx libsdlhandler libbginput
// Un .dcb compilado con BGD2 lista como dependencias libbggfx, libsdlhandler y libbginput: bgd3 debe cargarlo igual
// (ver bgdapps/bgdrtm/dcb_compat.h). Importa un modulo de cada tipo y usa una funcion de cada uno.
import "mod_gfx";
import "mod_input";
import "mod_sound";
import "mod_misc";

process main()
begin
    say("compat dcb: iniciado");
    say("key = " + key(_esc));
    say("joystick = " + joy_number());
    say("pantalla = " + (graphic_info(0, 0, G_WIDTH) >= 0));
    say("fin");
end

// Solo mod_input (+misc): las dependencias deben cargar gfx (mouse, ventana) y no caer por falta de globales
import "mod_input";
import "mod_misc";
process main()
begin
 frame; say("key="+key(_esc)); frame; say("fin");
end

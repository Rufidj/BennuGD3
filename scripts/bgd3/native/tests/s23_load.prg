// MUSIC_LOAD / SOUND_LOAD (sin dispositivo: devuelven 0 o error igual en ambos) y NET_OPEN con direccion vacia/ilegal.
import "libmod_sound";
import "libmod_net";
import "libmod_misc";

process main()
private int i; int a; int b;
begin
    say("music_load inexistente=" + music_load("s23_no_existe.ogg"));
    say("sound_load inexistente=" + sound_load("s23_no_existe.wav"));
    say("net_open=" + (net_open(0, 0, "", 0) != 0) + " " + (net_open(0, 0, "256.256.256.256", 1) != 0));
    for (i = 0; i < 3000; i++)
        a += music_load("s23_x" + i + ".ogg");
        b += sound_load("s23_x" + i + ".wav");
    end
    say("fin " + a + " " + b);
end

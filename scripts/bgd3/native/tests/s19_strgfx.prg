// Funciones de sound/input/gfx con cadenas que pasaron a plantilla con firma C. Necesita display y SDL_AUDIODRIVER=dummy (xvfb-run).
import "libmod_gfx";
import "libmod_sound";
import "libmod_input";
import "libmod_misc";

process main()
private
    int g; int t; int mid; int f; int sh;
begin
    set_mode(320, 240);
    say("decoder0=[" + get_music_decoder(0) + "] decoder999=[" + get_music_decoder(999) + "]");
    say("has mp3=" + has_music_decoder("MP3") + " has nope=" + has_music_decoder("nope") + " has vacia=" + has_music_decoder(""));
    say("title=[" + music_get_title() + "] tag=[" + music_get_title_tag() + "] artist=[" + music_get_artist_tag() + "] album=[" + music_get_album_tag() + "] copy=[" + music_get_copyright_tag() + "]");
    say("title(0)=[" + music_get_title(0) + "] tag(0)=[" + music_get_title_tag(0) + "] artist(0)=[" + music_get_artist_tag(0) + "]");
    say("joy_name=[" + joy_name() + "] joy_name(0)=[" + joy_name(0) + "]");
    g = map_new(32, 32, 8);
    say("map_name vacio=[" + map_name(0, g) + "]");
    map_set_name(0, g, "mi mapa de prueba");
    say("map_name=[" + map_name(0, g) + "] inexistente=[" + map_name(0, 9999) + "]");
    map_set_name(0, 9999, "x");
    say("map_save=" + map_save(0, g, "s19_tmp.png") + " inexistente=" + map_save(0, 9999, "s19_tmp2.png"));
    fremove("s19_tmp.png");
    t = write_in_map(0, "hola", 4);
    say("write_in_map>0=" + (t > 0));
    say("write_in_map2=" + write_in_map(0, g, 0, 2, 2, "hi", 0) + " destino inexistente=" + write_in_map(0, 9999, 0, 2, 2, "hi", 0));
    say("fpg_load=" + fpg_load("s19_no_existe.fpg") + " fnt_load=" + fnt_load("s19_no_existe.fnt"));
    sh = shader_create("", "");
    say("shader_create=" + sh);
    say("media_load=" + media_load("s19_no_existe.mp4", &mid));
end

// sonido: musica y efectos con el driver de audio "dummy" (los valores que se imprimen no dependen del tiempo).
// Cubre music_fade_in con posicion, duracion/bucle de la musica actual y de un handle, music_unload y sound_unload con puntero (liberan y ponen a 0).
// Los recursos se leen de examples/12-sound/res (BGD_ROOT lo exporta compare.sh).
import "libmod_sound";
import "libmod_misc";

process main()
private
    string root; int mus; int mus2; int snd; int ch; int i; double d; double d2;
begin
    root = getenv("BGD_ROOT");
    if (root == "") root = "../.."; end
    mus = music_load(root + "/examples/12-sound/res/songs/415511__vannipat__melody-loop-mix-128-bpm.ogg");
    snd = sound_load(root + "/examples/12-sound/res/fx/doors-sfx-2.ogg");
    say("cargado " + (mus != 0) + " " + (snd != 0));
    if (mus == 0 || snd == 0) say("sin dispositivo de audio"); let_me_alone(); return; end

    // duracion y bucle: por handle y de la musica actual (ninguna sonando todavia / ya sonando)
    d = music_get_duration(mus);
    say("duracion " + (d > 1.0) + " loop_start " + music_get_loop_start(mus) + " loop_end " + (music_get_loop_end(mus) >= 0.0) + " loop_len " + (music_get_loop_len(mus) >= 0.0));
    say("tipo " + (music_get_type(mus) != 0) + " titulo [" + music_get_title(mus) + "] tag [" + music_get_title_tag(mus) + "] artista [" + music_get_artist_tag(mus) + "]");

    // fade in con posicion inicial (6 s) y con posicion por defecto
    say("fade_in_pos " + music_fade_in(mus, 0, 500, 1.5));
    say("sonando " + music_is_playing() + " fading " + (music_is_fading() != 0));
    d2 = music_get_duration();
    say("duracion actual " + (d2 == d) + " loop_start_actual " + music_get_loop_start() + " loop_end_actual " + (music_get_loop_end() == music_get_loop_end(mus)) + " loop_len_actual " + (music_get_loop_len() == music_get_loop_len(mus)));
    say("tipo actual " + (music_get_type() == music_get_type(mus)) + " titulo_actual [" + music_get_title() + "] artista [" + music_get_artist_tag() + "] album [" + music_get_album_tag() + "] copy [" + music_get_copyright_tag() + "]");
    music_stop();
    say("parada " + music_is_playing());
    say("fade_in " + music_fade_in(mus, 0, 200) + " " + music_is_playing());
    music_fade_off(100);
    music_stop();

    // posicion de reproduccion y decodificadores disponibles
    say("posicion " + (music_get_playback_position(mus) >= 0.0) + " " + (music_get_time_position(mus) >= 0.0));
    say("decoders " + (get_num_music_decoders() > 0) + " [" + (get_music_decoder(0) != "") + "] fuera [" + get_music_decoder(9999) + "]");

    // volumen y posicion
    say("vol " + music_set_volume(64) + " " + music_get_volume(mus));
    music_play(mus, 0); music_set_playback_position(2.0); music_pause(); say("pausa " + music_is_paused()); music_resume(); music_stop();

    // efecto de sonido: canal, estado y descarga
    ch = sound_play(snd, 0);
    say("canal " + (ch >= 0) + " sonando " + sound_is_playing(ch));
    sound_pause(ch); say("pausado " + sound_is_paused(ch)); sound_resume(ch);
    sound_stop(ch); say("parado " + sound_is_playing(ch));

    // descarga con puntero: libera y deja la variable a 0
    mus2 = music_load(root + "/examples/12-sound/res/songs/415511__vannipat__melody-loop-mix-128-bpm.ogg");
    say("music_unload ptr " + music_unload(&mus2) + " -> " + mus2);
    say("sound_unload ptr " + sound_unload(&snd) + " -> " + snd);
    say("music_unload id " + music_unload(mus));
    // nulo: -1 sin puntero a una variable ya liberada
    mus = 0;
    say("fin");
    let_me_alone();
end

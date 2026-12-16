// Funciones de gfx/sound/input/misc que pasaron de @wrap a plantilla y que ningun programa del corpus ejercita.
// Necesita display (xvfb-run) y SDL_AUDIODRIVER=dummy: la salida es solo texto y debe ser igual en bgdi y en nativo.
import "libmod_gfx";
import "libmod_sound";
import "libmod_input";
import "libmod_misc";

process main()
private
    int g; int i; int l;
    byte pointer pal; byte pointer pal2;
    string cwd;
begin
    set_mode(320, 240);
    // misc
    cwd = cd();
    say("chdir=" + chdir(".") + " cd igual=" + (cd() == cwd) + " cd cambia=" + chdir("/") + " " + cd());
    chdir(cwd);
    l = list_create(); list_insertitem(l, 5); list_empty(l); say("lista vaciada=" + list_size(l)); list_free(l);
    pal = alloc(64); pal2 = alloc(64);
    mem_set(pal, 1, 8); mem_setw(pal + 8, 2, 4); mem_setd(pal + 16, 3, 2); mem_seti(pal + 24, 4, 1);
    mem_copy(pal2, pal, 32); mem_move(pal2 + 2, pal2, 8);
    say("mem_cmp=" + mem_cmp(pal, pal2, 32) + " pal[0]=" + pal[0] + " pal[8]=" + pal[8] + " pal2[2]=" + pal2[2]);
    free(pal); free(pal2);
    // gfx
    g = map_new(16, 16, 8);
    say("map ok=" + (g > 0));
    pal = alloc(1024);
    say("get_palette=" + map_get_palette(0, g, 0, 4, pal));
    pal[0] = 10; pal[1] = 20; pal[2] = 30; pal[3] = 255;
    say("set_palette=" + map_set_palette(0, g, 0, 1, pal));
    say("fpg_del=" + fpg_del(999));
    window_restore();
    say("shader lang=" + shader_get_language() + " min=" + shader_get_min_version() + " max=" + shader_get_max_version());
    free(pal);
    // (quitado: UNLOAD_MAP no existe)
    // sound (con el driver dummy)
    say("sound pause=" + sound_pause(0) + " resume=" + sound_resume(0));
    say("sound is_paused=" + sound_is_paused(0) + " is_fading=" + sound_is_fading(0) + " is_playing=" + sound_is_playing(0));
    say("fade_off=" + sound_fade_off(0, 100));
    say("set_location=" + sound_set_location(0, 90, 10) + " spatial=" + sound_set_spatial_position(0, 90, 10) + " position=" + set_position(0, 90, 10));
    say("ch panning=" + channel_set_panning(0, 100, 100) + " distance=" + channel_set_distance(0, 10) + " reverse=" + reverse_stereo(0, 1));
    say("music rewind=" + music_rewind() + " fading=" + music_is_fading() + " vol=" + music_get_volume(0) + " type=" + music_get_type(0));
    say("group chan=" + sound_group_channel(0, 0) + " channels=" + sound_group_channels(0, 1, 0) + " avail=" + sound_group_available(0));
    say("group count=" + sound_group_count(0) + " oldest=" + sound_group_oldest(0) + " newer=" + sound_group_newer(0));
    say("group halt=" + sound_group_halt(0) + " fade_out=" + sound_group_fade_out(0, 100));
    // input (con o sin mandos conectados)
    say("keyup=" + keyup(_a) + " numjoys=" + number_joy() + " " + joy_number());
    say("joy buttons=" + joy_buttons() + " " + joy_buttons(0) + " nbuttons=" + joy_numbuttons() + " axes=" + joy_axes() + " " + joy_axes(0));
    say("joy numaxes=" + joy_numaxes() + " hats=" + joy_numhats() + " balls=" + joy_numballs() + " select=" + joy_select(0));
    // con un mando real conectado (p. ej. un PS3 con acelerometro) la posicion de los ejes es ruido distinto en cada ejecucion: solo se imprime sin mandos
    if ( number_joy() == 0 )
        say("joy pos=" + joy_getposition(0) + " " + joy_getposition(0, 0) + " hat=" + joy_gethat(0) + " " + joy_gethat(0, 0));
    else
        say("joy pos=(hay mando: no determinista)");
    end
end

// sonido y musica (driver de audio dummy): carga, reproduccion, canales, volumen, estados
// EMBED: tono_corto.wav
import "libmod_sound";
import "libmod_misc";

process main()
private
    int w, w2, m, ch, ch2, i;
begin
    say( "init=" + soundsys_init() );
    w = sound_load( "tono_corto.wav" );
    w2 = sound_load( "tono_largo.wav" );
    say( "carga " + ( w != 0 ) + " " + ( w2 != 0 ) + " no=" + sound_load( "nada.wav" ) );
    ch = sound_play( w2 );
    ch2 = sound_play( w2, 0 );
    say( "canales " + ch + " " + ch2 + " sonando=" + sound_is_playing( ch ) );
    say( "vol canal=" + channel_set_volume( ch, 64 ) + " vol sonido=" + sound_set_volume( w2, 90 ) );
    sound_pause( ch ); say( "pausado=" + sound_is_paused( ch ) ); sound_resume( ch ); say( "pausado=" + sound_is_paused( ch ) );
    say( "stop=" + sound_stop( ch ) + " sonando=" + sound_is_playing( ch ) );
    say( "panning=" + channel_set_panning( ch2, 100, 200 ) + " distancia=" + channel_set_distance( ch2, 40 ) );
    say( "reservados=" + reserve_channels( 2 ) + " master=" + set_master_volume( 100 ) );
    sound_stop( -1 );
    say( "tras stop todos " + sound_is_playing( ch2 ) );
    for ( i = 0; i < 10; i++ ) ch = sound_play( w ); end
    say( "ultimo canal " + ch );
    m = music_load( "tono_largo.wav" );
    say( "musica " + ( m != 0 ) + " play=" + music_play( m, 0 ) + " sonando=" + music_is_playing() );
    say( "vol musica=" + music_set_volume( 50 ) );
    music_pause(); say( "pausada " + music_is_paused() ); music_resume();
    say( "stop=" + music_stop() + " " + music_is_playing() + " " + music_get_volume( 0 ) );
    music_unload( m );
    sound_unload( w ); sound_unload( w2 );
    soundsys_quit();
    say( "fin" );
    exit( "", 0 );
end

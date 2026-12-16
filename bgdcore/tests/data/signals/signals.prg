// BGD3 - escenario de senales/pausa/let_me_alone ejecutado en BGD2 real.
// La salida (signals_bgd2.expected) es la verdad de referencia de bgdcore/tests/test_signals.c.
import "libmod_misc";

global
    int ids[10];
    int lf[3];
    int r;
end

process node( int n )
begin
    ids[n] = id;
    if ( n == 1 ) node( 2 ); node( 3 ); end
    if ( n == 2 ) node( 4 ); end
    loop frame; end
end

process leaf( int k )
begin
    lf[k] = id;
    loop frame; end
end

function dump( string label, int ret )
private
    string s;
    int i;
begin
    s = label + " ret=" + ret + ":";
    for ( i = 1; i <= 5; i++ ) s = s + " " + get_status( ids[i] ); end
    for ( i = 0; i < 3; i++ )  s = s + " " + get_status( lf[i] );  end
    say( s );
end

process main()
begin
    node( 1 ); node( 5 );
    leaf( 0 ); leaf( 1 ); leaf( 2 );

    dump( "base", 0 );
    r = signal( ids[2], s_freeze );             dump( "freeze n2", r );
    r = signal( ids[2], s_wakeup );             dump( "wakeup n2", r );
    r = signal( ids[1], s_sleep_tree );         dump( "sleep_tree n1", r );
    r = signal( ids[1], s_wakeup );             dump( "wakeup n1 solo", r );
    r = signal( ids[1], s_wakeup_tree_force );  dump( "wakeup_tree_force n1", r );

    signal_action( ids[3], s_sleep, s_ign );
    r = signal( ids[3], s_sleep );              dump( "sleep n3 ignorado", r );
    r = signal( ids[3], s_sleep_force );        dump( "sleep_force n3", r );
    r = signal( ids[3], s_wakeup );             dump( "wakeup n3 ignorado?", r );
    signal_action( ids[3], s_sleep, s_dfl );
    r = signal( ids[3], s_wakeup );             dump( "wakeup n3", r );

    signal_action( ids[1], s_freeze_tree, s_ign );
    r = signal( ids[1], s_freeze_tree );        dump( "freeze_tree n1 ignorado", r );
    r = signal( ids[1], s_freeze_tree_force );  dump( "freeze_tree_force n1", r );
    r = signal( ids[1], s_wakeup_tree_force );  dump( "wakeup_tree_force n1 b", r );
    signal_action( ids[1], s_freeze_tree, s_dfl );

    r = signal( ids[1], 77 );                   dump( "senal invalida", r );
    r = signal( 999999, s_kill );               dump( "id inexistente", r );

    r = signal( type leaf, s_freeze );          dump( "freeze type leaf", r );
    r = signal( type leaf, s_wakeup );          dump( "wakeup type leaf", r );

    pause();                                    dump( "pause", 0 );
    r = signal( ids[2], s_kill );               dump( "kill n2 pausado", r );
    r = signal( ids[3], s_kill_tree );          dump( "kill_tree n3 pausado", r );
    resume();                                   dump( "resume", 0 );
    r = signal( ids[4], s_kill );               dump( "kill n4 (hijo de n2 muerto)", r );
    r = signal( ids[2], s_wakeup );             dump( "wakeup sobre KILLED", r );

    r = signal( all_process, s_sleep );         dump( "sleep ALL", r );
    say( "main=" + get_status( id ) );
    r = signal( all_process, s_wakeup_tree );   dump( "wakeup_tree ALL", r );

    let_me_alone();                             dump( "let_me_alone", 0 );
    say( "main=" + get_status( id ) );
    exit( "", 0 );
end

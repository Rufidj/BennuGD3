// procesos: orden de creacion y ejecucion, prioridades, FRAME parcial, senales, jerarquia, iteradores, exit codes
import "libmod_misc";

global
    int n_frames = 0;
    int shared = 0;
end

process trace_me( string name, int prio, int count )
private
    int i;
begin
    priority = prio;
    for ( i = 0; i < count; i++ )
        say( "f" + n_frames + " " + name + " i=" + i + " prio=" + priority );
        frame;
    end
end

process half( string name )
private
    int i;
begin
    for ( i = 0; i < 6; i++ )
        say( "f" + n_frames + " " + name + " paso " + i );
        frame( 50 );
    end
end

process child( int depth )
begin
    if ( depth > 0 ) child( depth - 1 ); child( depth - 1 ); end
    loop frame; end
end

process sleeper()
private
    int k;
begin
    loop
        shared++;
        k++;
        frame;
    end
end

process counter_proc()
begin
    loop n_frames++; frame; end
end

function int twice( int v )
begin
    return v * 2;
end

process retval( int v )
begin
    frame;
    return v;
end

process main()
private
    int a, b, c, i, id2, n, s;
begin
    counter_proc();
    priority = 100;
    trace_me( "A", 0, 3 );
    trace_me( "B", 5, 3 );
    trace_me( "C", -5, 3 );
    half( "H" );
    for ( i = 0; i < 5; i++ ) frame; end

    say( "twice=" + twice( 21 ) );

    a = sleeper();
    frame; frame;
    say( "shared=" + shared + " existe=" + exists( a ) );
    signal( a, s_sleep ); frame; frame;
    say( "dormido shared=" + shared );
    signal( a, s_wakeup ); frame; frame;
    say( "despierto shared=" + shared );
    signal( a, s_freeze ); frame; frame;
    say( "congelado shared=" + shared );
    signal( a, s_wakeup ); frame;
    signal( a, s_kill ); frame;
    say( "muerto existe=" + exists( a ) + " shared=" + shared );

    b = child( 3 );
    frame;
    n = 0;
    while ( get_id( type child ) ) n++; end
    say( "hijos=" + n );
    say( "padre ok=" + ( b.son != 0 ) );
    signal( b, s_kill_tree ); frame; frame;
    n = 0;
    while ( get_id( type child ) ) n++; end
    say( "hijos tras kill_tree=" + n );

    sleeper(); sleeper(); sleeper();
    frame;
    n = 0;
    while ( id2 = get_id( type sleeper ) ) n++; end
    say( "dormilones=" + n );
    signal( type sleeper, s_kill ); frame; frame;
    n = 0;
    while ( get_id( type sleeper ) ) n++; end
    say( "tras matar por tipo=" + n );

    sleeper(); child( 1 );
    frame;
    let_me_alone();
    frame; frame;
    say( "tras let_me_alone: sleeper=" + ( get_id( type sleeper ) != 0 ) + " child=" + ( get_id( type child ) != 0 ) );

    s = shared;
    a = sleeper();
    signal_action( a, s_kill, s_ign );
    signal( a, s_kill ); frame; frame;
    say( "ignora kill: existe=" + exists( a ) + " avanzo=" + ( shared > s ) );
    signal( a, s_kill_force ); frame; frame;
    say( "kill_force: existe=" + exists( a ) );

    c = retval( 7 );
    frame; frame;
    say( "retval existe=" + exists( c ) );
    say( "fin" );
    exit( "", 3 );
end

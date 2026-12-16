// planificador: prioridades que cambian en caliente, frame(n) parcial y > 100, clone, funciones con FRAME (padre en espera),
// retornos, senales a si mismo y a la descendencia, creacion y muerte a mitad de frame, ids
import "libmod_misc";

global
    int tick = 0;
    int clones = 0;
end

process clock()
begin
    priority = 1000;
    loop tick++; say( "--- tick " + tick ); frame; end
end

process shifter( string name )
private
    int i;
begin
    for ( i = 0; i < 8; i++ )
        say( name + " i=" + i + " prio=" + priority );
        if ( i == 2 ) priority = 50; end
        if ( i == 4 ) priority = -50; end
        if ( i == 6 ) priority = 0; end
        frame;
    end
    say( name + " fin" );
end

process partial( string name, int pct )
private
    int i;
begin
    for ( i = 0; i < 7; i++ )
        say( name + " p " + i );
        frame( pct );
    end
end

process cloner()
private
    int i;
    int hijo = 0;
begin
    priority = 5;
    clone
        hijo = 1;
        clones++;
    end
    for ( i = 0; i < 3; i++ )
        say( "clon hijo=" + hijo + " i=" + i + " father=" + ( father.id != 0 ) );
        frame;
    end
end

function int slow_add( int a, int b )
private
    int i;
begin
    for ( i = 0; i < 3; i++ ) say( "slow_add esperando " + i ); frame; end
    return a + b;
end

process caller()
private
    int r;
begin
    say( "caller antes" );
    r = slow_add( 2, 3 );
    say( "caller despues r=" + r );
    frame;
end

process spawner( int depth )
begin
    say( "spawner " + depth + " nace" );
    if ( depth > 0 )
        spawner( depth - 1 );
    end
    say( "spawner " + depth + " sigue" );
    frame;
    say( "spawner " + depth + " segundo frame" );
    frame;
end

process suicide()
begin
    say( "suicide antes" );
    signal( id, s_kill );
    say( "suicide despues de la senal (sigue hasta el frame)" );
    frame;
    say( "NO debe verse" );
end

process sleeper_self()
private
    int i;
begin
    for ( i = 0; i < 3; i++ )
        say( "self_sleep " + i );
        if ( i == 0 ) signal( id, s_sleep ); end
        frame;
    end
end

process main()
private
    int a, s, i, n;
begin
    clock();
    shifter( "S1" );
    shifter( "S2" );
    partial( "P30", 30 );
    partial( "P250", 250 );
    for ( i = 0; i < 3; i++ ) frame; end
    cloner();
    caller();
    spawner( 3 );
    suicide();
    s = sleeper_self();
    for ( i = 0; i < 4; i++ ) frame; end
    say( "despertando" );
    signal( s, s_wakeup );
    for ( i = 0; i < 8; i++ ) frame; end
    say( "clones=" + clones );
    n = 0;
    while ( get_id( 0 ) ) n++; end
    say( "vivos=" + n );
    a = shifter( "S3" );
    say( "id devuelto=" + ( a != 0 ) + " existe=" + exists( a ) );
    signal( a, s_kill_tree );
    say( "tras kill existe=" + exists( a ) );
    frame;
    say( "tras frame existe=" + exists( a ) );
    let_me_alone();
    frame;
    say( "fin main" );
end

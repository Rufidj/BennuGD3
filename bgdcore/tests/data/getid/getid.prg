// traza de GET_ID / EXISTS en BGD2; los ids se imprimen como indice de creacion
import "libmod_misc";

global
    int ids[9];
    int n;
end

function int idx( int quien )
private
    int i;
begin
    if ( quien == 0 ) return 0; end
    for ( i = 1; i <= n; i++ )
        if ( ids[i] == quien ) return i; end
    end
    return -1;
end

process A() begin loop frame; end end
process B() begin loop frame; end end

process main()
private
    int i, k;
    string s;
begin
    n = 1; ids[1] = id;
    k = A(); n++; ids[n] = k;
    k = B(); n++; ids[n] = k;
    k = A(); n++; ids[n] = k;
    k = A(); n++; ids[n] = k;
    k = B(); n++; ids[n] = k;
    frame;
    s = "tipoA";   for ( i = 0; i < 9; i++ ) s += " " + idx( get_id( type A ) ); end say( s );
    s = "tipoB";   for ( i = 0; i < 4; i++ ) s += " " + idx( get_id( type B ) ); end say( s );
    s = "todos";   for ( i = 0; i < 9; i++ ) s += " " + idx( get_id( 0 ) ); end say( s );
    s = "mezcla";  s += " " + idx( get_id( type A ) ) + " " + idx( get_id( type B ) ) + " " + idx( get_id( type A ) ); say( s );
    signal( ids[4], s_sleep );
    signal( ids[2], s_kill );
    s = "senales"; for ( i = 0; i < 5; i++ ) s += " " + idx( get_id( type A ) ); end say( s );
    frame;
    s = "frame2";  for ( i = 0; i < 4; i++ ) s += " " + idx( get_id( type A ) ); end say( s );
    s = "todos2";  for ( i = 0; i < 7; i++ ) s += " " + idx( get_id( 0 ) ); end say( s );
    s = "propio";  s += " " + idx( get_id( type main ) ) + " " + idx( get_id( type main ) ); say( s );
    s = "exists " + exists( 0 ) + " " + exists( ids[2] ) + " " + exists( ids[3] ) + " " + exists( ids[4] ) + " " + exists( type A ) + " " + exists( type B ) + " " + exists( type main ) + " " + exists( id ); say( s );
    // recorridos dejados a medias: cada FRAME los reinicia
    k = get_id( type A );
    frame;
    say( "tras_frame_tipo " + idx( get_id( type A ) ) );
    k = get_id( 0 ); k = get_id( 0 );
    frame;
    say( "tras_frame_todos " + idx( get_id( 0 ) ) );
    let_me_alone();
    frame;
    say( "solo " + exists( type A ) + " " + idx( get_id( type B ) ) + " " + idx( get_id( 0 ) ) + " " + idx( get_id( 0 ) ) );
    exit();
end

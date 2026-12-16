// teclado y raton: se imprime cada CAMBIO de estado; el arnes inyecta eventos con xdotool
// INPUT: mouse 40 30; wait; mousedown 1; wait; mouseup 1; wait; mouse 100 60; wait; mousedown 3; wait; mouseup 3; wait; click 4; wait; click 5; wait; keydown a; wait; keyup a; wait; keydown shift; wait; keydown b; wait; keyup b; wait; keyup shift; wait; keydown Left; wait; keyup Left; wait; keydown F5; wait; keyup F5; wait; keydown Escape; wait; keyup Escape
import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

global
    int g;
end

function string state()
private
    string s;
begin
    s = "k=" + key( _a ) + key( _b ) + key( _left ) + key( _f5 ) + key( _l_shift ) + " scan=" + keyboard.scan_code + " ascii=" + keyboard.ascii + " sh=" + keyboard.shift_status;
    s += " m=" + mouse.x + "," + mouse.y + " b=" + mouse.left + mouse.middle + mouse.right + " w=" + mouse.wheelup + mouse.wheeldown;
    return s;
end

process target()
private
    int col, pcol;
begin
    graph = g; x = 100; y = 60;
    loop
        col = ( collision( type mouse ) != 0 );
        if ( col != pcol ) say( "colision raton=" + col ); pcol = col; end
        frame;
    end
end

process main()
private
    string s, prev;
    int i;
begin
    set_mode( 200, 120 );
    set_fps( 100, 0 );
    g = map_new( 30, 30 ); map_clear( 0, g, rgba( 255, 255, 0, 255 ) );
    target();
    mouse.graph = map_new( 4, 4 ); map_clear( 0, mouse.graph, rgba( 0, 255, 0, 255 ) );
    say( "inicial " + state() );
    prev = state();
    say( "READY" );
    for ( i = 0; i < 3000; i++ )
        frame;
        s = state();
        if ( s != prev ) say( s ); prev = s; end
        if ( key( _esc ) ) say( "esc" ); break; end
    end
    say( "fin" );
    exit( "", 0 );
end

// graficos: mapas, dibujo sobre mapa, colisiones, matematicas de proceso, cajas, texto, render de frames
import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

global
    int g, g2, hits;
end

function string rowdump( int map, int row, int w )
private
    int i;
    int h;
begin
    for ( i = 0; i < w; i++ ) h = h * 31 + map_get_pixel( 0, map, i, row ); end
    return "" + h;
end

function string screenhash()
private
    int s, i, j;
    int h;
begin
    s = screen_get();
    for ( j = 0; j < 48; j += 3 )
        for ( i = 0; i < 64; i += 3 ) h = h * 31 + map_get_pixel( 0, s, i, j ); end
    end
    map_del( 0, s );
    return "" + h;
end

process box( int px, int py )
begin
    graph = g2; x = px; y = py;
    loop frame; end
end

process mover()
private
    int i, id2;
begin
    graph = g; x = 10; y = 24;
    loop
        x += 4;
        id2 = collision( type box );
        if ( id2 )
            hits++;
            say( "colision en x=" + x + " con dx=" + ( id2.x - x ) + " cbox=" + collision_info.collided_cbox +
                 " pen=" + collision_info.penetration_x + "," + collision_info.penetration_y );
        end
        say( "x=" + x + " dist=" + get_dist( get_id( type box ) ) + " ang=" + get_angle( get_id( type box ) ) );
        frame;
        if ( x >= 54 ) return; end
    end
end

process main()
private
    int i, m, a, b, fnt, t, r;
    double px, py;
begin
    set_mode( 64, 48 );
    set_fps( 0, 0 );

    g = map_new( 8, 8 ); map_clear( 0, g, rgba( 255, 0, 0, 255 ) );
    g2 = map_new( 10, 6 ); map_clear( 0, g2, rgba( 0, 255, 0, 255 ) );
    say( "info " + map_info( 0, g2, G_WIDTH ) + "x" + map_info( 0, g2, G_HEIGHT ) );

    m = map_new( 32, 16 ); map_clear( 0, m, rgba( 0, 0, 64, 255 ) );
    drawing_map( 0, m );
    drawing_color( rgba( 255, 255, 255, 255 ) );
    draw_line( 0, 0, 31, 15 );
    draw_rectangle( 4, 4, 12, 8 );
    draw_rectangle_filled( 20, 2, 6, 6 );
    draw_circle( 8, 8, 6 );
    draw_circle_filled( 24, 10, 4 );
    drawing_map( 0, 0 );
    for ( i = 0; i < 16; i += 5 ) say( "fila " + i + " " + rowdump( m, i, 32 ) ); end

    a = map_clone( 0, m );
    map_put_pixel( 0, a, 1, 1, rgba( 1, 2, 3, 255 ) );
    say( "clone " + ( map_get_pixel( 0, a, 1, 1 ) == rgba( 1, 2, 3, 255 ) ) + " " + rowdump( a, 1, 32 ) );
    b = map_new( 32, 16 ); map_clear( 0, b, rgba( 0, 0, 0, 255 ) );
    map_block_copy( 0, b, 2, 2, m, 0, 0, 20, 12, 0 );
    say( "block " + rowdump( b, 4, 32 ) + " " + rowdump( b, 10, 32 ) );
    map_put( 0, b, 0, g, 16, 8 );
    say( "put " + rowdump( b, 8, 32 ) );

    point_set( 0, g2, 1, 2, 3 );
    say( "cpoint " + point_get( 0, g2, 1, &i, &r ) + " " + i + "," + r );

    fnt = 0;
    say( "texto " + text_width( fnt, "Hola BGD" ) + "x" + text_height( fnt, "Hola BGD" ) );

    box( 40, 24 );
    frame;
    mover();
    for ( i = 0; i < 14; i++ ) frame; end
    say( "colisiones=" + hits );

    x = 20; y = 20; graph = g; angle = 30000; size = 150;
    get_real_point( id, 1, &px, &py );
    say( "real " + px + " " + py );
    advance( 10.0 );
    say( "advance " + x + " " + y );
    xadvance( 90000, 5.0 );
    say( "xadvance " + x + " " + y );
    say( "region_out=" + region_out( id, 0 ) );
    x = 500;
    say( "region_out lejos=" + region_out( id, 0 ) );
    x = 20; y = 20; angle = 0; size = 100;
    t = write( 0, 2, 2, 0, "ABC" );
    frame; frame;
    say( "pantalla " + screenhash() );
    alpha = 128; angle = 45000; size = 200; z = -10;
    box( 24, 22 );
    frame; frame;
    say( "pantalla2 " + screenhash() );
    write_delete( t );
    signal( type box, s_kill );
    flags = 1; x = 32; y = 24;
    frame; frame;
    say( "pantalla3 " + screenhash() );
    say( "mouse " + mouse.x + " " + mouse.y + " " + collision( type mouse ) );
    say( "tecla " + key( _a ) + " " + key( _esc ) );
    exit( "", 0 );
end

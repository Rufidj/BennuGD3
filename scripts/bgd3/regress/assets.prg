// carga de FPG/FNT/MAP reales, texto, scroll
import "libmod_gfx";
import "libmod_misc";

function string screenhash()
private
    int s, i, j;
    int h;
begin
    s = screen_get();
    for ( j = 0; j < 240; j += 7 )
        for ( i = 0; i < 320; i += 7 ) h = h * 31 + map_get_pixel( 0, s, i, j ); end
    end
    map_del( 0, s );
    return "" + h;
end

process spr( int f, int g, int px, int py )
begin
    file = f; graph = g; x = px; y = py;
    loop frame; end
end

process main()
private
    int f, fnt, i, n, w, h, cam, m;
begin
    set_mode( 320, 240 );
    set_fps( 0, 0 );
    f = fpg_load( "numbers.fpg" );
    say( "fpg " + ( f > 0 ) + " existe1=" + map_exists( f, 1 ) );
    for ( i = 1; i < 999; i++ ) if ( map_exists( f, i ) ) n++; w += map_info( f, i, G_WIDTH ); h += map_info( f, i, G_HEIGHT ); end end
    say( "graficos=" + n + " w=" + w + " h=" + h );
    fnt = fnt_load( "columns.fnt" );
    say( "fnt " + ( fnt > 0 ) + " " + text_width( fnt, "12345" ) + "x" + text_height( fnt, "12345" ) );
    m = map_load( "score.map" );
    say( "map " + ( m > 0 ) + " " + map_info( 0, m, G_WIDTH ) + "x" + map_info( 0, m, G_HEIGHT ) + " px=" + map_get_pixel( 0, m, 30, 30 ) );
    scroll_start( 0, 0, m, 0, 0, 3 );
    cam = spr( 0, m, 50, 50 );
    cam.graph = 0;
    scroll[0].camera = cam;
    write( fnt, 4, 4, 0, "1234567890" );
    i = 0;
    spr( f, 0, 100, 100 );
    for ( i = 1; i < 999; i++ ) if ( map_exists( f, i ) ) spr( f, i, 160, 120 ); break; end end
    for ( i = 0; i < 4; i++ )
        cam.x += 23; cam.y += 11;
        frame;
        say( "frame " + i + " " + screenhash() + " scroll " + scroll[0].x0 + "," + scroll[0].y0 );
    end
    scroll_stop( 0 );
    fade_off( 0 );
    for ( i = 0; i < 6; i++ ) frame; end      // la lectura de pantalla justo tras el fade no es determinista
    say( "negro " + screenhash() );
    exit( "", 0 );
end

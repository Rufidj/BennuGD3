// red de seguridad de libmod_gfx/libbggfx: huella de la pantalla completa (o de un mapa) en cada escena
import "libmod_gfx";
import "libmod_input";
import "libmod_misc";

global
    int g, g2, sheet;
    int scr_x, scr_y;
end

function string maphash( int map, int w, int h )
private
    int i, j, k, suma, distintos, v, prev;
begin
    k = 7;
    for ( j = 0; j < h; j++ )
        for ( i = 0; i < w; i++ )
            v = map_get_pixel( 0, map, i, j );
            k = k * 1000003 + v;
            if ( v != prev ) distintos++; prev = v; end
        end
    end
    return "" + k + "/" + distintos;
end

function int pantalla( string nombre )
private
    int s;
begin
    s = screen_get();
    say( nombre + " " + maphash( s, 96, 64 ) );
    map_del( 0, s );
    return 0;
end

process quieto( int gr, int px, int py )
begin
    graph = gr; x = px; y = py;
    loop frame; end
end

process camara()
begin
    x = 10; y = 10;
    loop x += 3; y += 2; frame; end
end

process en_scroll( int gr, int px, int py )
begin
    ctype = c_scroll; graph = gr; x = px; y = py; z = -5;
    loop frame; end
end

process main()
private
    int i, m, f, t, t2, p1, p2, r, a, b, h, n;
    int32 pts[11];
    float fpts[11];
    int valor;
    string cadena;
    double real_;
    int * path;
    int * res;
begin
    set_mode( 96, 64 );
    set_fps( 0, 0 );

    g = map_new( 12, 10 ); map_clear( 0, g, rgba( 200, 40, 40, 255 ) );
    map_put_pixel( 0, g, 0, 0, rgba( 255, 255, 255, 255 ) ); map_put_pixel( 0, g, 11, 3, rgba( 0, 255, 255, 255 ) );
    g2 = map_new( 20, 14 ); map_clear( 0, g2, rgba( 40, 200, 40, 255 ) );
    drawing_map( 0, g2 ); drawing_color( rgba( 0, 0, 255, 255 ) ); draw_rectangle_filled( 2, 2, 6, 4 ); draw_line( 0, 13, 19, 0 ); drawing_map( 0, 0 );

    // 1) primitivas como objetos de dibujo, con mezcla, grosor, z, mover y borrar
    drawing_color( rgba( 255, 255, 0, 255 ) );
    a = draw_rectangle_filled( 4, 4, 20, 14 );
    drawing_color( rgba( 0, 128, 255, 128 ) );
    drawing_blendmode( blend_normal );
    b = draw_circle_filled( 22, 16, 10 );
    drawing_z( -10 );
    drawing_color( rgba( 255, 0, 255, 255 ) );
    draw_set_thickness( 3.0 );
    h = draw_line( 0, 63, 95, 20 );
    draw_set_thickness( 1.0 );
    draw_ellipse( 60, 20, 18, 9, 0 );
    draw_arc( 75, 45, 12, 0, 120000 );
    draw_sector_filled( 40, 45, 12, 8, 30000, 200000 );
    draw_triangle_filled( 50, 2, 60, 18, 42, 14 );
    draw_rectangle_round( 66, 2, 26, 12, 4 );
    draw_curve( 2, 40, 20, 20, 40, 62, 60, 40, 12 );
    frame; frame; pantalla( "dibujo-objetos" );
    draw_move( a, 30, 30 ); draw_delete( b );
    frame; frame; pantalla( "dibujo-movido" );
    draw_delete( 0 );
    drawing_blendmode( blend_disabled );
    drawing_z( 0 );

    // 2) primitivas sobre un mapa, incluidas las de varios puntos
    m = map_new( 96, 64 ); map_clear( 0, m, rgba( 10, 10, 10, 255 ) );
    drawing_map( 0, m );
    pts[0] = 2; pts[1] = 2; pts[2] = 30; pts[3] = 6; pts[4] = 18; pts[5] = 28; pts[6] = 4; pts[7] = 20; pts[8] = 2; pts[9] = 2;
    // DRAW_POINTS/LINES/RECTANGLES solo existen con ENABLE_MULTIDRAW (no definido)
    for ( i = 0; i < 10; i++ ) fpts[i] = pts[i]; end
    fpts[0] = 50; fpts[2] = 90; fpts[4] = 70; fpts[6] = 55;
    drawing_color( rgba( 0, 255, 0, 255 ) );     draw_polyline( 4, &fpts, 1 );
    drawing_color( rgba( 0, 0, 255, 255 ) );     draw_polygon_filled( 4, &fpts );
    drawing_color( rgba( 255, 128, 0, 255 ) );
    draw_point( 70, 5 );
    draw_circle( 70, 20, 9 ); draw_ellipse_filled( 30, 45, 14, 7, 0 ); draw_arc_filled( 60, 45, 12, 10000, 250000 );
    draw_sector( 84, 45, 10, 6, 90000, 300000 ); draw_triangle( 40, 20, 56, 36, 38, 34 ); draw_rectangle_round_filled( 2, 52, 30, 10, 3 );
    drawing_map( 0, 0 );
    say( "mapa " + maphash( m, 96, 64 ) );
    quieto( m, 48, 32 );
    frame; frame; pantalla( "mapa-en-proceso" );
    signal( type quieto, s_kill ); frame;

    // 3) procesos: angulo, escala, espejo, alpha, color, mezcla, z, recorte, centro, regiones
    p1 = quieto( g2, 24, 20 );
    p1.angle = 30000; p1.size = 150;
    p2 = quieto( g, 34, 24 );
    p2.size_x = 300; p2.size_y = 200; p2.flags = b_hmirror; p2.alpha = 160; p2.z = -1;
    frame; frame; pantalla( "transformados" );
    p1.color_r = 80; p1.blendmode = blend_add; p1.flags = b_vmirror;
    p2.angle = 135000; p2.z = 1;
    frame; frame; pantalla( "color-mezcla-z" );
    region_define( 1, 10, 8, 30, 24 );
    p1.region = 1; p2.clip.x = 2; p2.clip.y = 2; p2.clip.w = 6; p2.clip.h = 5;
    p2.center.x = 0; p2.center.y = 0;
    frame; frame; pantalla( "region-recorte-centro" );
    say( "region_out " + region_out( p1, 1 ) + " " + region_out( p2, 1 ) );
    say( "geom " + get_angle_de( p1, p2 ) + " " + get_dist_de( p1, p2 ) );
    signal( type quieto, s_kill ); frame;

    // 4) texto
    t = write( 0, 48, 4, 1, "Centrado" );
    t2 = write( 0, 94, 60, 8, "abajo-der" );
    valor = 12345;
    write_var( 0, 2, 20, 0, valor );
    frame; frame; pantalla( "texto" );
    write_move( t, 10, 30 ); valor = -7; text.alpha = 100; write_set_rgba( t2, 0, 255, 0, 200 );
    frame; frame; pantalla( "texto-movido" );
    say( "medidas " + text_width( 0, "Hola mundo" ) + "x" + text_height( 0, "Hola" ) );
    write_delete( all_text ); text.alpha = 255;
    cadena = "var cadena"; real_ = 2.5;
    write_var( 0, 2, 4, 0, cadena ); write_var( 0, 2, 20, 0, real_ );
    frame; frame; pantalla( "texto-var-cadena" );
    cadena = "cambiada " + valor; real_ = -7.25;
    frame; frame; pantalla( "texto-var-cambiada" );
    write_delete( all_text );
    f = write_in_map( 0, "EN MAPA", 4 );
    say( "write_in_map " + map_info( 0, f, G_WIDTH ) + "x" + map_info( 0, f, G_HEIGHT ) + " " + maphash( f, map_info( 0, f, G_WIDTH ), map_info( 0, f, G_HEIGHT ) ) );

    // 5) fondo y scroll con camara
    background.graph = g2; background.flags = 0;
    frame; frame; pantalla( "fondo" );
    background.graph = 0;
    m = map_new( 40, 30 ); map_clear( 0, m, rgba( 0, 60, 90, 255 ) );
    drawing_map( 0, m ); drawing_color( rgba( 255, 255, 255, 255 ) ); draw_line( 0, 0, 39, 29 ); draw_rectangle( 5, 5, 20, 12 ); drawing_map( 0, 0 );
    scroll_start( 0, 0, m, g2, 0, 15 );
    en_scroll( g, 60, 40 );
    p1 = camara();
    scroll[0].camera = p1;
    for ( i = 0; i < 6; i++ ) frame; end
    pantalla( "scroll-camara" );
    say( "scroll " + scroll[0].x0 + " " + scroll[0].y0 );
    scroll[0].camera = 0; scroll[0].x0 = 17; scroll[0].y0 = 9; scroll[0].alpha = 150; scroll[0].flags1 = b_hmirror;
    frame; frame; pantalla( "scroll-manual" );
    // con PAUSE el motor congela el scroll (y los fundidos)
    pause();
    scroll[0].x0 = 3; scroll[0].y0 = 4; scroll[0].flags1 = 0;
    frame; frame; pantalla( "scroll-en-pausa" );
    resume();
    frame; frame; pantalla( "scroll-reanudado" );
    scroll_stop( 0 ); signal( type en_scroll, s_kill ); signal( type camara, s_kill ); frame;

    // 6) fundidos
    quieto( g2, 48, 32 );
    frame;
    fade_off( 100000 ); frame; frame; say( "fading " + fade_info.fading ); pantalla( "fade-off" );
    fade_on( 100000 ); frame; frame; say( "fading " + fade_info.fading ); pantalla( "fade-on" );
    fade( 50, 150, 100, 200, 100000 ); frame; frame; pantalla( "fade-color" );
    fade_on( 0 ); frame; frame;
    signal( type quieto, s_kill ); frame;

    // 7) operaciones con mapas
    m = map_new( 48, 32 ); map_clear( 0, m, rgba( 0, 0, 0, 255 ) );
    map_put( 0, m, 0, g, 6, 6 );
    map_put( 0, m, 0, g2, 24, 18, 45000, 120, 120, b_hmirror, 255, 200, 100, 180 );
    map_block_copy( 0, m, 30, 2, g2, 2, 1, 14, 10, 0, 255, 255, 255, 128, blend_normal );
    a = map_clone( 0, m );
    map_clear( 0, a, rgba( 9, 9, 9, 255 ), 2, 2, 10, 6 );
    say( "map_put " + maphash( m, 48, 32 ) );
    say( "map_clear " + maphash( a, 48, 32 ) );
    say( "info " + graphic_info( 0, g2, G_WIDTH ) + " " + graphic_info( 0, g2, G_CENTER_X ) + " " + graphic_info( 0, 0, G_WIDTH ) );
    center_set( 0, g, 1, 2 );
    say( "centro " + graphic_info( 0, g, G_CENTER_X ) + "," + graphic_info( 0, g, G_CENTER_Y ) + " total=" + point_get_total( 0, g ) );

    // 8) colisiones: cajas, circulos y cajas definidas
    p1 = quieto( g2, 40, 30 );
    p2 = quieto( g, 52, 30 );
    frame;
    say( "colision " + ( colisiona( p1, p2 ) ) );
    p2.x = 70; frame; say( "colision lejos " + colisiona( p1, p2 ) );
    box_set( 0, g2, 1, shape_circle, 0, 0, 30, 30 );
    box_set( 0, g, 1, shape_box, -20, 0, 40, 10 );
    p2.x = 66; frame; say( "colision cajas " + colisiona( p1, p2 ) );
    box_remove( 0, g2, 1 ); box_remove( 0, g, 1 );
    signal( type quieto, s_kill ); frame;

    // 9) avance, punto real y busqueda de caminos
    x = 20; y = 20; graph = g; angle = 30000; size = 150;
    get_real_point( id, 1, &r, &n ); say( "real " + r + " " + n );
    advance( 10.0 ); say( "advance " + x + " " + y );
    graph = 0;
    m = map_new( 12, 10 ); map_clear( 0, m, rgba( 0, 0, 0, 255 ) );
    drawing_map( 0, m ); drawing_color( rgba( 255, 255, 255, 255 ) ); draw_line( 5, 0, 5, 7 ); drawing_map( 0, 0 );
    path = path_new( 0, m );
    res = path_find( path, 1, 1, 10, 1, 0 );
    say( "camino " + ( res != 0 ) );
    if ( res ) path_free_results( res ); end
    path_destroy( path );

    // cursor del raton (lo dibuja libbginput con el motor)
    mouse.graph = g; mouse.x = 40; mouse.y = 30; mouse.angle = 20000; mouse.alpha = 180;
    frame; frame; pantalla( "cursor" );
    mouse.graph = 0;
    say( "fin" );
    exit( "", 0 );
end

function string get_angle_de( int a, int b )
begin
    return "" + fget_angle( a.x, a.y, b.x, b.y );
end

function string get_dist_de( int a, int b )
begin
    return "" + fget_dist( a.x, a.y, b.x, b.y );
end

function int colisiona( int quien, int otro_id )
private
    int r;
begin
    x = quien.x; y = quien.y; graph = quien.graph;
    r = collision( otro_id );
    return ( r != 0 );
end

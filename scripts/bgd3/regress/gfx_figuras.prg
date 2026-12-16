// figuras propias de SDL_gpu, pixel a pixel, con grosor 1 y 3
import "libmod_gfx";
import "libmod_misc";

global
    float pts[] = 10.0, 8.0, 80.0, 12.0, 66.0, 52.0, 20.0, 44.0;

global
    int fondo;

function ver( string nombre )
private
    int s, i, j, n;
    int h;
begin
    frame; frame;
    s = screen_get();
    for ( j = 0; j < 64; j++ )
        for ( i = 0; i < 96; i++ )
            h = h * 31 + map_get_pixel( 0, s, i, j );
            if ( map_get_pixel( 0, s, i, j ) != fondo ) n++; end
        end
    end
    map_del( 0, s );
    say( nombre + " pixeles=" + n + " hash=" + h );
    draw_delete( 0 );
    frame;
end

process main()
private
    int t, s;
begin
    set_mode( 96, 64 );
    set_fps( 0, 0 );
    frame; frame;
    s = screen_get(); fondo = map_get_pixel( 0, s, 0, 0 ); map_del( 0, s );
    for ( t = 1; t <= 3; t += 2 )
        draw_set_thickness( t );
        drawing_color( rgba( 255, 255, 255, 255 ) );
        draw_arc( 48, 32, 20, 0, 120000 );                  ver( "arco g" + t );
        draw_arc( 48, 32, 20, 90000, 340000 );              ver( "arco-largo g" + t );
        draw_arc_filled( 48, 32, 20, 10000, 250000 );       ver( "arco-relleno g" + t );
        draw_ellipse( 48, 32, 30, 17, 0 );                  ver( "elipse g" + t );
        draw_ellipse( 48, 32, 30, 17, 30000 );              ver( "elipse-girada g" + t );
        draw_ellipse_filled( 48, 32, 30, 17, 0 );           ver( "elipse-rellena g" + t );
        draw_sector( 48, 32, 25, 12, 30000, 200000 );       ver( "sector g" + t );
        draw_sector_filled( 48, 32, 25, 12, 30000, 200000 ); ver( "sector-relleno g" + t );
        draw_rectangle_round( 10, 8, 60, 40, 8 );           ver( "rect-redondo g" + t );
        draw_rectangle_round_filled( 10, 8, 60, 40, 8 );    ver( "rect-redondo-relleno g" + t );
        draw_polygon( 4, &pts );                            ver( "poligono g" + t );
        draw_polygon_filled( 4, &pts );                     ver( "poligono-relleno g" + t );
        draw_polyline( 4, &pts, 0 );                        ver( "polilinea-abierta g" + t );
        draw_polyline( 4, &pts, 1 );                        ver( "polilinea-cerrada g" + t );
        draw_circle( 48, 32, 25 );                          ver( "circulo g" + t );
        draw_circle_filled( 48, 32, 25 );                   ver( "circulo-relleno g" + t );
        draw_curve( 2, 40, 20, 2, 60, 62, 90, 10, 16 );     ver( "curva g" + t );
        draw_triangle( 40, 6, 80, 50, 10, 40 );             ver( "triangulo g" + t );
        draw_triangle_filled( 40, 6, 80, 50, 10, 40 );      ver( "triangulo-relleno g" + t );
        draw_line( 10, 8, 80, 50 );                         ver( "linea g" + t );
        draw_point( 30, 20 );                               ver( "punto g" + t );
    end
    exit();
end

// que pixeles de los extremos enciende cada figura
import "libmod_gfx";
import "libmod_misc";

global
    int fondo;

function string lit( int s, int px, int py )
begin
    if ( map_get_pixel( 0, s, px, py ) != fondo ) return "si"; end
    return "no";
end

function ver( string nombre, int ax, int ay, int bx, int by )
private
    int s;
begin
    frame; frame;
    s = screen_get();
    say( nombre + ": en (" + ax + "," + ay + ")=" + lit( s, ax, ay ) + " en (" + bx + "," + by + ")=" + lit( s, bx, by ) );
    map_del( 0, s );
    draw_delete( 0 );
    frame;
end

process main()
private
    int s;
begin
    set_mode( 96, 64 );
    frame; frame;
    s = screen_get(); fondo = map_get_pixel( 0, s, 0, 0 ); map_del( 0, s );
    drawing_color( rgba( 255, 255, 255, 255 ) );
    draw_line( 10, 20, 30, 20 );               ver( "linea horizontal, extremos", 10, 20, 30, 20 );
    draw_line( 40, 10, 40, 30 );               ver( "linea vertical, extremos", 40, 10, 40, 30 );
    draw_point( 30, 20 );                      ver( "punto y el de abajo", 30, 20, 30, 21 );
    draw_triangle( 10, 10, 50, 10, 10, 40 );   ver( "triangulo, vertices", 50, 10, 10, 40 );
    draw_triangle_filled( 10, 10, 50, 10, 10, 40 ); ver( "triangulo relleno, lado de arriba e izquierdo", 30, 10, 10, 25 );
    exit();
end

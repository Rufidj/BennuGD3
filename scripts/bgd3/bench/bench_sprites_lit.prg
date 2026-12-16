// BGD3 - benchmark base: N procesos-sprite con movimiento, rotacion, escala y alpha.
// Uso: bgdi bench_sprites.dcb [N=1000] [FRAMES=600]
// Mide frames/seg sin limite de fps (set_fps(0,0)). Salida: una linea parseable.
import "libmod_gfx";
import "libmod_misc";

global
    int frames_total = 600;
    int t0;
    int n_sprites = 1000;
end

process sprite( int g, double x0, double y0 )
private
    double dx = 1.5;
    double dy = 1.0;
begin
    graph = g;
    x = x0; y = y0;
    loop
        x += dx; y += dy;
        if ( x < 0 || x > 1280 ) dx = -dx; end
        if ( y < 0 || y > 720  ) dy = -dy; end
        angle += 1000;
        size = 80 + (angle / 1000) % 40;
        alpha = 128 + (angle / 1000) % 127;
        frame;
    end
end

process main()
private
    int g, i, f;
begin
    if ( argc > 1 ) n_sprites = atoi( argv[1] ); end
    if ( argc > 2 ) frames_total = atoi( argv[2] ); end

    set_mode( 1280, 720 );
    set_fps( 0, 0 );

    g = map_new( 32, 32 );
    map_clear( 0, g, rgba( 255, 128, 0, 255 ) );

    for ( i = 0; i < n_sprites; i++ )
        sprite( g, rand( 0, 1280 ), rand( 0, 720 ) );
    end

    frame;                       // primer frame: creacion
    t0 = get_timer();
    for ( f = 0; f < frames_total; f++ ) frame; end

    i = 0; g = screen_get();
    for ( f = 0; f < 720; f += 4 ) for ( t0 = 0; t0 < 1280; t0 += 4 ) if ( map_get_pixel( 0, g, t0, f ) != 0 && map_get_pixel( 0, g, t0, f ) != rgba(0,0,0,255) ) i++; end end end
    say( "LIT " + (i * 16) );
    say( "BENCH sprites=" + n_sprites + " frames=" + frames_total + " ms=" + ( get_timer() - t0 ) );
    exit( "", 0 );
end

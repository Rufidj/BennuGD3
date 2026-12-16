// map_put_pixel sobre graficos recien creados y reescalado con map_put: es lo que hace BubbleBobble para construir su mapa de dureza
// (Copy_To_Maps escribe los bloques de nivel en un grafico pequeno y map_xput lo amplia x16 sobre el mapa de dureza, que se lee con map_get_pixel).
// Regresion: con SDL_GPU, gr_put_pixel salia sin escribir cuando el grafico no tenia copia en RAM (solo textura), el mapa de dureza
// quedaba sin plataformas y personajes y enemigos las atravesaban (BGD2 anterior al 27-11-2026, commit 35af4f4).
import "libmod_gfx";
import "libmod_misc";

global
    int small, big, c;
    int px, py, ok, n0, n1, n2, n3, nother;
    int cols[ 3 ];
end

process main()
begin
    set_mode( 320, 240 );

    // los mismos valores que usa get_pixel_idx del juego: 0x040404 suelo/techo, 0x202020 plataforma, 0x404040 otro
    cols[ 0 ] = rgba( 4, 4, 4, 255 );
    cols[ 1 ] = rgba( 32, 32, 32, 255 );
    cols[ 2 ] = rgba( 64, 64, 64, 255 );

    small = map_new( 38, 32 );
    map_clear( 0, small, 0 );

    // fila de suelo, fila de plataforma y un bloque suelto
    for ( px = 5; px < 33; px++ )
        map_put_pixel( 0, small, px, 4, cols[ 0 ] );
        map_put_pixel( 0, small, px, 10, cols[ 1 ] );
    end
    map_put_pixel( 0, small, 20, 20, cols[ 2 ] );

    // el pixel escrito tiene que poder leerse tal cual
    ok = 1;
    for ( px = 5; px < 33; px++ )
        if ( map_get_pixel( 0, small, px, 4 ) != cols[ 0 ] ) ok = 0; end
        if ( map_get_pixel( 0, small, px, 10 ) != cols[ 1 ] ) ok = 0; end
    end
    if ( map_get_pixel( 0, small, 20, 20 ) != cols[ 2 ] ) ok = 0; end
    if ( map_get_pixel( 0, small, 0, 0 ) != 0 ) ok = 0; end
    say( "put_pixel/get_pixel ok=" + ok );

    // reescalado x16 como map_xput( file, dst, src, x, y, 0, 1600, 0 )
    big = map_new( 608, 512 );
    map_clear( 0, big, 0 );
    map_put( 0, big, 0, small, 304, 256, 0, 1600, 1600, 0, 255, 255, 255, 255 );

    // recuento de colores del mapa grande (muestreo cada 2 pixeles)
    for ( py = 0; py < 512; py += 2 )
        for ( px = 0; px < 608; px += 2 )
            c = map_get_pixel( 0, big, px, py );
            if ( c == 0 ) n0++;
            elseif ( c == cols[ 0 ] ) n1++;
            elseif ( c == cols[ 1 ] ) n2++;
            elseif ( c == cols[ 2 ] ) n3++;
            else nother++; end
        end
    end
    say( "escalado: vacio=" + n0 + " suelo=" + n1 + " plataforma=" + n2 + " otro=" + n3 + " mezclas=" + nother );

    // un punto dentro de la fila de plataforma (fila 10 del pequeno -> y = 10 * 16) y uno en el aire
    say( "sobre plataforma ok=" + ( map_get_pixel( 0, big, 12 * 16 + 8, 10 * 16 + 8 ) == cols[ 1 ] ) );
    say( "en el aire ok=" + ( map_get_pixel( 0, big, 12 * 16 + 8, 7 * 16 + 8 ) == 0 ) );
end

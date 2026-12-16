// recursos empaquetados en el .dcb (xfiles): fpg, fnt, map y texto, sin los ficheros en disco
// EMBED: numbers.fpg columns.fnt score.map datos.txt
import "libmod_gfx";
import "libmod_misc";

process main()
private
    int f, fnt, m, fp, i, n;
    string s;
begin
    set_mode( 320, 240 );
    f = fpg_load( "numbers.fpg" );
    for ( i = 1; i < 999; i++ ) if ( map_exists( f, i ) ) n++; end end
    say( "fpg graficos=" + n );
    fnt = fnt_load( "columns.fnt" );
    say( "fnt " + text_width( fnt, "12345" ) );
    m = map_load( "score.map" );
    say( "map " + map_info( 0, m, G_WIDTH ) + "x" + map_info( 0, m, G_HEIGHT ) + " px=" + map_get_pixel( 0, m, 5, 5 ) );
    fp = fopen( "datos.txt", O_READ );
    say( "fopen=" + ( fp != 0 ) + " len=" + flength( fp ) );
    while ( !feof( fp ) ) say( "[" + fgets( fp ) + "]" ); end
    fseek( fp, 3, SEEK_SET );
    say( "tras seek [" + fgets( fp ) + "] pos=" + ftell( fp ) );
    fclose( fp );
    say( "existe=" + fexists( "datos.txt" ) + " no=" + fexists( "nada.txt" ) );
    exit( "", 0 );
end

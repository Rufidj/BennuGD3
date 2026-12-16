// ALLOC / CALLOC / REALLOC / FREE: paridad con BGD2 (malloc, calloc, realloc, free de C; ALLOC no inicializa, CALLOC pone a cero,
// REALLOC conserva el prefijo y NO pone a cero lo nuevo). Solo se lee lo que se ha escrito o lo que CALLOC garantiza.
import "libmod_misc";

process main()
private
    int pointer p;
    int pointer q;
    int pointer r;
    byte pointer bp;
    int i, bad, sum;
begin
    // CALLOC: todo a cero
    p = ( int pointer ) calloc( 16, sizeof( int ) );
    bad = 0;
    for ( i = 0; i < 16; i++ ) if ( p[i] != 0 ) bad++; end end
    say( "calloc a cero: " + ( bad == 0 ) );

    // REALLOC crece conservando el prefijo
    for ( i = 0; i < 16; i++ ) p[i] = i * 3; end
    p = ( int pointer ) realloc( p, 64 * sizeof( int ) );
    bad = 0;
    for ( i = 0; i < 16; i++ ) if ( p[i] != i * 3 ) bad++; end end
    say( "realloc crece, prefijo intacto: " + ( bad == 0 ) );
    for ( i = 16; i < 64; i++ ) p[i] = i; end
    sum = 0; for ( i = 0; i < 64; i++ ) sum += p[i]; end
    say( "suma tras escribir lo nuevo: " + sum );

    // REALLOC encoge conservando lo que cabe
    p = ( int pointer ) realloc( p, 8 * sizeof( int ) );
    bad = 0;
    for ( i = 0; i < 8; i++ ) if ( p[i] != i * 3 ) bad++; end end
    say( "realloc encoge, prefijo intacto: " + ( bad == 0 ) );

    // ALLOC: sin inicializar; solo se escribe y se lee lo propio
    q = ( int pointer ) alloc( 10 * sizeof( int ) );
    for ( i = 0; i < 10; i++ ) q[i] = 100 + i; end
    sum = 0; for ( i = 0; i < 10; i++ ) sum += q[i]; end
    say( "alloc escribir/leer: " + sum );

    // memoria de bytes: calloc de 1 byte por elemento y acceso por indice
    bp = ( int pointer ) calloc( 33, 1 );
    bad = 0;
    for ( i = 0; i < 33; i++ ) if ( bp[i] != 0 ) bad++; end end
    bp[32] = 200; bp[0] = 7;
    say( "calloc bytes a cero: " + ( bad == 0 ) + " extremos " + bp[0] + " " + bp[32] );

    // REALLOC( NULL, n ) se comporta como ALLOC
    r = NULL;
    r = ( int pointer ) realloc( r, 4 * sizeof( int ) );
    r[0] = 11; r[3] = 33;
    say( "realloc(NULL): " + ( r != NULL ) + " " + r[0] + " " + r[3] );

    say( "free: " + free( p ) + free( q ) + free( bp ) + free( r ) );
    say( "fin" );
end

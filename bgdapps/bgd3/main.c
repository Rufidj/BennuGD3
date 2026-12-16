/* bgd3: lanzador de BGD3. `bgd3 build ...` llama a bgd3c y `bgd3 run ...` a bgd3i, los que estan junto a el
 * (o en el PATH). No hace nada mas: un juego se distribuye sin el y sin el compilador. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

static int usage( int code ) {
    fprintf( code ? stderr : stdout,
             "bgd3 - BennuGD 3 Launcher\n\n"
             "Usage: bgd3 build [options] <source.prg>     compile (bgd3c)\n"
             "       bgd3 run   [options] <program> [args] run (bgd3i)\n" );
    return code;
}

/* Carpeta de este ejecutable, con la barra final; "" si no se puede saber (se busca en el PATH) */
static void own_dir( char * dir, size_t size ) {
    size_t len = 0;
    dir[0] = '\0';
#ifdef _WIN32
    len = GetModuleFileNameA( NULL, dir, ( DWORD ) size );
    if ( len >= size ) len = 0;
#elif defined( __APPLE__ )
    uint32_t n = ( uint32_t ) size;
    if ( !_NSGetExecutablePath( dir, &n ) ) len = strlen( dir );
#else
    ssize_t n = readlink( "/proc/self/exe", dir, size - 1 );
    if ( n > 0 ) len = ( size_t ) n;
#endif
    while ( len && dir[len - 1] != '/' && dir[len - 1] != '\\' ) len--;
    dir[len] = '\0';
}

#ifdef _WIN32
/* Anade un argumento a la linea de ordenes con las comillas que espera el CRT */
static void quote( char * out, const char * arg ) {
    char * p = out + strlen( out );
    if ( p != out ) *p++ = ' ';
    *p++ = '"';
    for ( ;; ) {
        int slashes = 0;
        while ( *arg == '\\' ) { arg++; slashes++; }
        if ( !*arg || *arg == '"' ) slashes = slashes * 2 + ( *arg == '"' );
        while ( slashes-- ) *p++ = '\\';
        if ( !*arg ) break;
        *p++ = *arg++;
    }
    *p++ = '"';
    *p = '\0';
}
#endif

int main( int argc, char * argv[] ) {
    const char * tool;
    char path[4096];

    if ( argc < 2 ) return usage( 1 );
    if ( !strcmp( argv[1], "build" ) ) tool = "bgd3c";
    else if ( !strcmp( argv[1], "run" ) ) tool = "bgd3i";
    else return usage( strcmp( argv[1], "help" ) && strcmp( argv[1], "--help" ) );

    own_dir( path, sizeof path - 16 );
    strcat( path, tool );

#ifdef _WIN32
    size_t size = strlen( path ) * 2 + 8;
    for ( int i = 2; i < argc; i++ ) size += strlen( argv[i] ) * 2 + 4;
    char * cmd = calloc( size, 1 );
    if ( !cmd ) return 1;
    quote( cmd, path );
    for ( int i = 2; i < argc; i++ ) quote( cmd, argv[i] );

    STARTUPINFOA si = { sizeof si };
    PROCESS_INFORMATION pi;
    DWORD code = 1;
    if ( !CreateProcessA( NULL, cmd, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi ) ) {
        fprintf( stderr, "bgd3: cannot run %s (error %lu)\n", tool, GetLastError() );
        return 127;
    }
    WaitForSingleObject( pi.hProcess, INFINITE );
    GetExitCodeProcess( pi.hProcess, &code );
    return ( int ) code;
#else
    argv[1] = path;
    if ( strchr( path, '/' ) ) execv( path, argv + 1 );
    else execvp( path, argv + 1 );
    fprintf( stderr, "bgd3: cannot run %s: %s\n", path, strerror( errno ) );
    return 127;
#endif
}

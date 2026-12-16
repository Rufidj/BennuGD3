// tipos, cadenas, structs, arrays, punteros, matematicas, ordenacion, listas, conversiones
import "libmod_misc";

type tpoint
    int x, y;
    string name;
    float f;
end

global
    tpoint pts[4];
    int arr[9];
    byte bytes[7];
    double dbl = 3.5;
    string s1 = "Hola Mundo";
end

function show_arr()
private
    int i;
    string r;
begin
    for ( i = 0; i < 10; i++ ) r += arr[i] + ","; end
    say( r );
end

process main()
private
    int i, j, x;
    int * p;
    string s;
    float f;
    short sh;
    int32 i32;
    uint32 u32;
    uint8 u8;
begin
    for ( i = 0; i < 10; i++ ) arr[i] = ( i * 7 + 3 ) % 10; end
    show_arr();
    sort( arr ); show_arr();
    p = &arr[2]; *p = 100; p++; *p = 101; show_arr();
    say( "sizeof int=" + sizeof( int ) + " tpoint=" + sizeof( tpoint ) );

    for ( i = 0; i < 5; i++ ) pts[i].x = 5 - i; pts[i].y = i * i; pts[i].name = "p" + i; pts[i].f = i / 3.0; end
    ksort( pts, pts[0].x );
    for ( i = 0; i < 5; i++ ) say( pts[i].name + " " + pts[i].x + " " + pts[i].y + " " + pts[i].f ); end

    say( len( s1 ) + " " + ucase( s1 ) + " " + lcase( s1 ) );
    say( substr( s1, 2, 4 ) + "|" + substr( s1, -3 ) + "|" + strrev( s1 ) );
    say( find( s1, "o" ) + " " + find( s1, "o", 3 ) + " " + find( s1, "zz" ) );
    say( "[" + trim( "  x y  " ) + "] [" + lpad( "7", 4 ) + "] [" + rpad( "7", 4 ) + "]" );
    say( strcasecmp( s1, "hola mundo" ) + " " + strtok( s1, " " ) );
    say( itoa( -123 ) + " " + atoi( "456abc" ) + " " + atof( "2.25" ) + " " + ftoa( 1.5 ) );
    say( format( 1234567 ) + " " + format( 3.14159, 2 ) + " " + chr( 65 ) + asc( "Z" ) );
    say( regex( "([0-9]+)-([a-z]+)", "xx 42-abc yy" ) + " " + regex_replace( "o+", "0", s1 ) );

    say( "7/2=" + 7 / 2 + " 7%3=" + 7 % 3 + " -7/2=" + ( -7 / 2 ) + " 7.0/2=" + 7.0 / 2 );
    say( "shifts " + ( 1 << 40 ) + " " + ( -16 >> 2 ) + " bits " + ( 0xF0 | 0x0F ) + " " + ( 0xFF & 0x18 ) + " " + ( 5 ^ 3 ) + " " + ( ~5 ) );
    sh = 40000; i32 = 0x7FFFFFFF; i32++; u32 = -1; u8 = 300;
    say( "overflow " + sh + " " + i32 + " " + u32 + " " + u8 );
    say( "abs=" + abs( -3 ) + " pow=" + pow( 2, 10 ) + " sqrt=" + sqrt( 2 ) + " fmod=" + fmod( 7.5, 2 ) );
    say( "round=" + round( 2.5 ) + " floor=" + floor( -2.5 ) + " ceil=" + ceil( -2.5 ) + " trunc=" + trunc( -2.5 ) );
    say( "trig " + sin( 30000 ) + " " + cos( 60000 ) + " " + tan( 45000 ) + " " + atan2( 1, 1 ) );
    say( "fgang=" + fget_angle( 0, 0, 100, -100 ) + " fgdist=" + fget_dist( 0, 0, 3, 4 ) );
    say( "near=" + near_angle( 0, 90000, 30000 ) + " dist " + get_distx( 45000, 100 ) + " " + get_disty( 45000, 100 ) );
    say( "max=" + max( 3, 9 ) + " min=" + min( 3, 9 ) + " clamp=" + clamp( 15, 0, 10 ) );

    rand_seed( 12345 );
    s = "";
    for ( i = 0; i < 8; i++ ) s += rand( 0, 99 ) + " "; end
    say( "rand " + s );

    say( "switch:" );
    for ( i = 0; i < 6; i++ )
        switch ( i )
            case 0: say( "cero" ); end
            case 1, 2: say( "uno o dos" ); end
            case 3..4: say( "rango" ); end
            default: say( "otro" ); end
        end
    end
    exit( "", 0 );
end

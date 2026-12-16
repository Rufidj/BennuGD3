// ficheros, directorios, comprimidos, save/load de estructuras, ftime
import "libmod_misc";

type trec
    int a;
    string name;
    double d;
    int v[3];
end

process main()
private
    int fp, i, n;
    string s;
    trec r, r2;
    int data[9], data2[9];
begin
    fp = fopen( "reg_text.txt", O_WRITE );
    fputs( fp, "linea uno" );
    fputs( fp, "linea dos con ñ" );
    fclose( fp );
    fp = fopen( "reg_text.txt", O_READ );
    while ( !feof( fp ) )
        s = fgets( fp );
        say( "[" + s + "]" );
    end
    say( "len=" + flength( fp ) );
    fclose( fp );

    r.a = 42; r.name = "registro"; r.d = 2.5; r.v[0] = 1; r.v[1] = 2; r.v[2] = 3; r.v[3] = 4;
    fp = fopen( "reg_bin.dat", O_WRITE );
    fwrite( fp, r );
    fclose( fp );
    fp = fopen( "reg_bin.dat", O_READ );
    fread( fp, r2 );
    say( r2.a + " " + r2.name + " " + r2.d + " " + r2.v[0] + r2.v[1] + r2.v[2] + r2.v[3] );
    say( "pos=" + ftell( fp ) );
    fseek( fp, 0, SEEK_SET );
    say( "pos tras seek=" + ftell( fp ) );
    fclose( fp );

    for ( i = 0; i < 10; i++ ) data[i] = i * i; end
    save( "reg_save.dat", data );
    load( "reg_save.dat", data2 );
    s = "";
    for ( i = 0; i < 10; i++ ) s += data2[i] + " "; end
    say( s );

    fp = fopen( "reg_gz.dat", O_ZWRITE );
    fwrite( fp, data );
    fclose( fp );
    say( "gz existe=" + fexists( "reg_gz.dat" ) );
    fp = fopen( "reg_gz.dat", O_READ );
    fread( fp, data2 );
    fclose( fp );
    say( "gz ultimo=" + data2[9] );

    mkdir( "reg_dir" );
    save( "reg_dir/a.x", data ); save( "reg_dir/b.x", data ); save( "reg_dir/c.y", data );
    n = 0; s = "";
    while ( ( s = glob( "reg_dir/*.x" ) ) != "" ) n++; say( s + " " + fileinfo.size ); end
    say( "ficheros x=" + n );
    rm( "reg_dir/a.x" ); rm( "reg_dir/b.x" ); rm( "reg_dir/c.y" );
    say( "rmdir=" + rmdir( "reg_dir" ) );
    fmove( "reg_text.txt", "reg_text2.txt" );
    say( "movido " + fexists( "reg_text.txt" ) + " " + fexists( "reg_text2.txt" ) );
    fremove( "reg_text2.txt" ); fremove( "reg_bin.dat" ); fremove( "reg_save.dat" ); fremove( "reg_gz.dat" );
    say( ftime( "%Y-%m-%d %H:%M", 1700000000 ) );
    exit( "", 0 );
end

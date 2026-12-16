// BGD3 - traza de planificacion de BGD2 (verdad de referencia para proto/test_contract.c)
import "libmod_misc";

global
    int f = 0;
    int idc;
end

process D()
begin
    say( "f=" + f + " D.1" ); frame;
    say( "f=" + f + " D.2" );
end

process A()
begin
    say( "f=" + f + " A.1" ); priority = 5; frame;
    say( "f=" + f + " A.2" ); D(); frame;
    say( "f=" + f + " A.3" ); frame;
    say( "f=" + f + " A.4" );
end

process B()
begin
    say( "f=" + f + " B.1" ); frame;
    say( "f=" + f + " B.2" ); signal( idc, s_kill ); frame;
    say( "f=" + f + " B.3" ); frame;
    say( "f=" + f + " B.4" );
end

process C()
begin
    say( "f=" + f + " C.1" ); frame;
    say( "f=" + f + " C.2" ); frame;
    say( "f=" + f + " C.3" ); frame;
    say( "f=" + f + " C.4" );
end

process E()
private
    int n = 1;
begin
    loop
        say( "f=" + f + " E." + n ); n++;
        frame( 50 );
    end
end

process main()
begin
    say( "f=" + f + " main.1" );
    A(); B();
    idc = C();
    E();
    loop
        frame;
        f++;
        say( "f=" + f + " main.loop" );
        if ( f == 4 ) exit( "", 0 ); end
    end
end

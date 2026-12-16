import "libmod_misc";

type pt
    int x;
    int y;
    string nombre;
end

process main()
private
    int a[4] = 5, 3, 9, 1;
    int b[4];
    pt p[2];
    pt q[2];
    int f;
    int i;
    int v = 42, w;
    string s;
begin
    p[0].x = 1; p[0].y = 2; p[0].nombre = "uno";
    p[1].x = 3; p[1].y = 4; p[1].nombre = "dos";
    save("tmp_typed.bin", a);
    load("tmp_typed.bin", b);
    for ( i = 0; i < 4; i++ ) say("b[" + i + "]=" + b[i]); end
    save("tmp_typed2.bin", p);
    load("tmp_typed2.bin", q);
    say("q0=" + q[0].x + "," + q[0].y + "," + q[0].nombre + " q1=" + q[1].x + "," + q[1].y + "," + q[1].nombre);
    f = fopen("tmp_typed3.bin", O_WRITE);
    fwrite(f, v);
    fclose(f);
    f = fopen("tmp_typed3.bin", O_READ);
    fread(f, w);
    fclose(f);
    say("w=" + w);
    sort(a);
    for ( i = 0; i < 4; i++ ) say("a[" + i + "]=" + a[i]); end
    s = glob("*.bin");
    say("glob: " + s);
end

import "libmod_misc";
type pt
    int x;
    int y;
    string name;
    byte tag[3];
end
type box
    pt a;
    pt pts[2];
    int n;
end
global int cnt = 0;
process main()
private
    box b1; box b2; pt p1; pt p2; int i;
begin
    call outer;
    say("cnt=" + cnt);
    p1.x = 3; p1.y = 4; p1.name = "origen"; p1.tag[0] = 7; p1.tag[2] = 9;
    p2 = p1;
    p1.x = 99;
    say("p2=" + p2.x + "," + p2.y + "," + p2.name + "," + p2.tag[0] + p2.tag[2]);
    b1.a = p1; b1.pts[1].x = 55; b1.pts[1].name = "uno"; b1.n = 2;
    b2 = b1;
    b1.a.x = 1; b1.pts[1].x = 2;
    say("b2=" + b2.a.x + "," + b2.pts[1].x + "," + b2.pts[1].name + "," + b2.n);
    return;

outer:
    cnt += 1;
    call inner;
    cnt += 100;
    return;

inner:
    cnt += 10;
    call leaf;
    return;

leaf:
    cnt += 1000;
    return;
end

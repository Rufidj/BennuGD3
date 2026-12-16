// Funciones matematicas, de cadenas (clases de caracteres), de ordenacion y de proceso que pasaron a firma C: misma salida en bgdi y nativo.
import "libmod_misc";

global
    int arr[9] = 5, 3, 9, 1, 7, 2, 8, 4, 6;
    struct rec[3]
        int k;
        string n;
    end = 30, "c", 10, "a", 20, "b", 15, "d";
    string sa[4];
end

process helper()
begin
    loop frame; end
end

process main()
private
    double a; double b; double c; double d;
    double x1; double y1; double x2; double y2; double qx; double qy;
    int i; int pid; int p;
begin
    say("sgn " + sgn(-3.5) + " " + sgn(0.0) + " " + sgn(2.0));
    say("round " + round(2.5) + " " + round(-2.5) + " " + round(2.4));
    say("floor " + floor(-2.5) + " " + floor(2.5) + " ceil " + ceil(-2.5) + " " + ceil(2.1) + " trunc " + trunc(-2.9) + " " + trunc(2.9));
    say("frac " + frac(2.75) + " " + frac(-2.75) + " decimal " + decimal(3.125));
    say("rad " + rad(180000) + " deg " + deg(3.14159));
    say("exp " + exp(1.0) + " log " + log(2.718281828) + " log10 " + log10(1000.0));
    say("mod " + mmod(7.5, 2.0) + " " + mmod(-7.5, 2.0) + " " + modulus(7.5, 2.0));
    say("tan " + tan(45000) + " acos " + acos(0.5) + " asin " + asin(0.5) + " atan " + atan(1.0) + " atan2 " + atan2(1.0, 2.0));
    a = 1.0; b = 0.0; c = a / b; d = c - c;
    say("isinf " + isinf(c) + " " + isinf(a) + " isnan " + isnan(d) + " " + isnan(a) + " finite " + finite(a) + " " + finite(c));
    say("mag " + mag(3.0, 4.0) + " between " + between(5.0, 1.0, 9.0) + " " + between(15.0, 1.0, 9.0));
    say("lerp " + lerp(10.0, 20.0, 0.25) + " invlerp " + invlerp(10.0, 20.0, 12.5) + " rangechk " + rangechk(5.0, 1.0, 3.0) + " " + rangechk(2.0, 1.0, 3.0));
    say("normalize " + normalize(370.0, 0.0, 360.0) + " " + normalize(-10, 0, 360));
    say("intersect " + intersect(0.0, 0.0, 10.0, 10.0, 0.0, 10.0, 10.0, 0.0, &qx, &qy) + " " + qx + "," + qy);
    say("intersect_circle " + intersect_circle(0.0, 0.0, 5.0, 8.0, 0.0, 5.0, &qx, &qy, &x1, &y1) + " " + qx + "," + qy + " " + x1 + "," + y1);
    say("intersect_line_circle " + intersect_line_circle(-10.0, 0.0, 10.0, 0.0, 5.0, 0.0, 0.0, &qx, &qy, &x1, &y1) + " " + qx + "," + qy);
    ortho(0.0, 0.0, 10.0, 0.0, 3.0, 4.0, &qx, &qy); say("ortho " + qx + "," + qy);
    project(0.0, 0.0, 10.0, 0.0, 3.0, 4.0, &qx, &qy, &x1, &y1); say("project " + qx + "," + qy + " " + x1 + "," + y1);
    for (i = 0; i < 128; i++)
        if (isalpha(i)) p += 1; end
        if (isspace(i)) p += 100; end
        if (isnum(i)) p += 10000; end
        if (isxnum(i)) p += 1000000; end
        if (isalnum(i)) p += 100000000; end
        if (iswordchar(i)) p += 10000000000; end
        if (iswordfirst(i)) p += 1000000000000; end
    end
    say("clases " + p);
    pid = helper();
    frame;
    say("tipo " + get_type(pid) + " estado " + get_status(pid) + " main " + get_status(son));
    sort(arr); say("sort " + arr[0] + arr[1] + arr[2] + arr[3] + arr[4] + arr[5] + arr[6] + arr[7] + arr[8]);
    ksort(rec, rec[0].k); say("ksort " + rec[0].n + rec[1].n + rec[2].n + rec[3].n);
    ksort(rec, rec[0].n); say("ksort n " + rec[0].n + rec[1].n + rec[2].n + rec[3].n);
    ksort(rec, rec[0].k, 2); say("ksort n2 " + rec[0].n + rec[1].n + rec[2].n + rec[3].n);
    sort(arr, 4); say("sort 4 " + arr[0] + arr[1] + arr[2] + arr[3]);
    for (i = 0; i < 5000; i++) a += sgn(a) + floor(a) + exp(0.001) + atan2(a, 1.0); end
    say("fin " + (a > 0));
end

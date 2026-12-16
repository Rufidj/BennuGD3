// misc: realloc, pause()/resume() sin argumentos, isort (quicksort con clave) y arrays de cadenas (string_new_array...).
// Mismo resultado en bgdi y nativo.
import "libmod_misc";

global
    int cnt;
    int data[7] = 50, 10, 40, 30, 20, 60, 5;
    struct rec[4]
        int key;
        int extra;
    end = 4, 400, 2, 200, 3, 300, 1, 100, 5, 500;
    float fl[4] = 3.5, -1.25, 9.0, 0.5, 2.0;

process contador()
begin
    loop cnt++; frame; end
end

process main()
private
    int pointer p;
    string pointer sp;
    int i; int a; int b; int c;
begin
    // realloc conserva el contenido y permite crecer
    p = alloc(16);
    p[0] = 11; p[1] = 22;
    p = realloc(p, 64);
    p[7] = 77;
    say("realloc " + p[0] + " " + p[1] + " " + p[7]);
    p = realloc(p, 8);
    say("realloc2 " + p[0]);
    free(p);

    // pause() sin argumentos pausa a los demas procesos; resume() los reactiva
    contador();
    frame; frame; frame;
    a = cnt;
    pause();
    frame; frame; frame;
    b = cnt;
    resume();
    frame; frame; frame;
    c = cnt;
    say("pause " + (a > 0) + " " + (b == a) + " " + (c > b));

    // isort: puntero, tamano de elemento, numero de elementos, desplazamiento de la clave, tamano de la clave, tipo (0 entero, 1 real)
    isort(&data, sizeof(int), 7, 0, sizeof(int), 0);
    say("isort int " + data[0] + " " + data[1] + " " + data[2] + " " + data[3] + " " + data[4] + " " + data[5] + " " + data[6]);
    isort(&rec, sizeof(rec[0]), 5, 0, sizeof(int), 0);
    say("isort rec " + rec[0].key + ":" + rec[0].extra + " " + rec[1].key + ":" + rec[1].extra + " " + rec[2].key + ":" + rec[2].extra + " " + rec[3].key + ":" + rec[3].extra + " " + rec[4].key + ":" + rec[4].extra);
    isort(&fl, sizeof(float), 5, 0, sizeof(float), 1);
    say("isort float " + fl[0] + " " + fl[1] + " " + fl[2] + " " + fl[3] + " " + fl[4]);

    // arrays de cadenas
    sp = string_new_array(3);
    sp[0] = "uno"; sp[1] = "dos"; sp[2] = "tres";
    say("newarray " + string_size_array(sp) + " " + sp[0] + " " + sp[1] + " " + sp[2]);
    string_resize_array(&sp, 5);
    sp[4] = "cinco";
    say("resize " + string_size_array(sp) + " " + sp[0] + " " + sp[2] + " [" + sp[3] + "] " + sp[4]);
    string_del_array(&sp);
    sp = string_new_array();
    say("newarray vacio " + string_size_array(sp));
    string_del_array(&sp);
    sp = string_newa(2); sp[1] = "alias"; say("newa " + string_sizea(sp) + " " + sp[1]); string_dela(&sp);

    // string_dump (volcado de depuracion de la tabla de cadenas) no se compara: bgdi imprime la tabla y el nativo, que no la tiene, no imprime nada
end

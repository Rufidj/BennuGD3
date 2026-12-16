// red: un servidor y un cliente TCP y UDP en el mismo programa (loopback): is_new_connection, is_message_incoming,
// getavailablebytes, getReceiveBufferSize y getremoteaddr, mas la entrada nula.
import "libmod_net";
import "libmod_misc";

#define TPORT 38771
#define UPORT 38772

process main()
private
    int pointer srv; int pointer cli; int pointer conn; int pointer evt; int pointer ctx; int pointer socks; int pointer events;
    int n; int r; char buf[63]; char msg[15] = "hola udp";
begin
    // ---- UDP ----
    srv = net_open(NET_MODE_SERVER, NET_PROTO_UDP, "", UPORT);
    cli = net_open(NET_MODE_CLIENT, NET_PROTO_UDP, "127.0.0.1", UPORT);
    say("udp abiertos " + (srv != 0) + " " + (cli != 0));
    if (srv == 0 || cli == 0) say("sin red"); let_me_alone(); return; end
    say("udp antes " + net_is_message_incoming(srv) + " " + net_getavailablebytes(srv));
    say("udp send " + net_send(cli, &msg, 9));
    socks = list_create(); events = list_create(); list_insertItem(socks, srv);
    n = net_wait(socks, 1000, events);
    say("udp wait " + n);
    say("udp despues " + net_is_message_incoming(srv) + " " + (net_getavailablebytes(srv) >= 9) + " buffer " + (net_getReceiveBufferSize(srv) > 0));
    r = net_recv(srv, &buf, 63);
    say("udp recv " + r + " [" + buf + "] nueva_conexion " + net_is_new_connection(srv));
    say("udp vacio " + net_is_message_incoming(srv) + " " + net_getavailablebytes(srv));
    net_close(srv); net_close(cli);

    // ---- TCP ----
    srv = net_open(NET_MODE_SERVER, NET_PROTO_TCP, "", TPORT);
    cli = net_open(NET_MODE_CLIENT, NET_PROTO_TCP, "127.0.0.1", TPORT);
    say("tcp abiertos " + (srv != 0) + " " + (cli != 0));
    if (srv == 0 || cli == 0) say("sin red tcp"); let_me_alone(); return; end
    socks = list_create(); events = list_create(); list_insertItem(socks, srv);
    n = net_wait(socks, 1000, events);
    say("tcp wait " + n);
    ctx = NULL; conn = NULL;
    while ((evt = list_walk(events, &ctx)))
        say("tcp evento nueva_conexion " + net_is_new_connection(evt) + " remoto " + net_getremoteaddr(evt));
        conn = evt;
    end
    if (conn != NULL)
        list_insertItem(socks, conn);
        say("tcp send " + net_send(cli, &msg, 9));
        events = list_create();
        n = net_wait(socks, 1000, events);
        say("tcp wait2 " + n);
        say("tcp entrante " + net_is_message_incoming(conn) + " bytes " + (net_getavailablebytes(conn) >= 9) + " buffer " + (net_getReceiveBufferSize(conn) > 0));
        r = net_recv(conn, &buf, 63);
        say("tcp recv " + r + " [" + buf + "] nueva_conexion " + net_is_new_connection(conn));
        net_close(conn);
    end
    net_close(cli); net_close(srv);

    // ---- punteros nulos: no deben fallar ----
    say("nulos " + net_is_message_incoming(NULL) + " " + net_getavailablebytes(NULL) + " " + net_getReceiveBufferSize(NULL) + " " + net_is_new_connection(NULL));
    let_me_alone();
    say("fin");
end

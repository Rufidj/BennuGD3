import "libmod_misc";

process hijo( int ini )
public
    int pub_a = 5;
    string pub_s = "hola";
private
    int priv = 7;
begin
    pub_a += ini;
    frame;
    pub_a += 100;
    pub_s = pub_s + "!";
    frame;
end

process main()
private hijo h;
begin
    h = hijo(10);
    say("a=" + h.pub_a + " s=" + h.pub_s);
    frame;
    say("a=" + h.pub_a + " s=" + h.pub_s);
    frame;
end

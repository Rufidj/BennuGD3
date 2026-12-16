// Demo of the vec2 user module: same output with bgd3i (DCB) and with bgd3c -t c (native C). See README.md.
import "libmod_misc";    // say()
import "libmod_vec2";

process main()
begin
    say( "dot    = " + vec2_dot( 1.0, 2.0, 3.0, 4.0 ) );     // 11
    say( "length = " + vec2_length( 3.0, 4.0 ) );            // 5
    say( "hash   = " + vec2_hash( "bennu" ) );
    say( "hash2  = " + vec2_hash( "bennu" + "gd" ) );
    say( "name   = " + vec2_name() );
    say( "calls  = " + vec2_calls() );                       // 5
    vec2_hit(); vec2_hit();
    say( "hits   = " + vec2_hit() + " (this process), global " + vec2_info.calls );     // 3, 3
    child();
    say( "after child: hits = " + vec2_hits + ", global " + vec2_info.calls );             // 3, 5
end

process child()
begin
    vec2_hit(); vec2_hit();
    say( "child  = " + vec2_hits + " (its own local)" );                                // 2
end

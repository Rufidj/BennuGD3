import "libmod_misc";
process main()
begin
    say("argc=" + argc + " argv0=" + (argv[0] != "") + " argv1=[" + argv[1] + "]");
end

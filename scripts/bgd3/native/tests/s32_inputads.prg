// input (joy_set con 4 y 5 argumentos sobre mandos inexistentes: vuelve -1 sin tocar nada) y ads (en escritorio son stubs: no fallan y devuelven siempre lo mismo).
// joy_set con un mando real (rumble/led) no se puede comprobar sin hardware.
import "libmod_input";
import "libmod_ads";
import "libmod_iap";
import "libmod_misc";

process main()
private int i;
begin
    // mandos que no pueden existir (indice fuera de rango o negativo)
    say("joy_set4 " + joy_set(62, JOY_SET_RUMBLE, 100, 100) + " " + joy_set(-1, JOY_SET_LED, 1, 2) + " " + joy_set(500, JOY_SET_RUMBLE_TRIGGERS, 1, 2));
    say("joy_set5 " + joy_set(62, JOY_SET_RUMBLE, 100, 100, 50) + " " + joy_set(-1, JOY_SET_LED, 1, 2, 3) + " " + joy_set(62, 9999, 1, 2, 3));
    say("joy_query fuera " + joy_query(62, 0) + " " + joy_is_attached(62) + " " + joy_buttons(62) + " " + joy_axes(62) + " " + joy_numhats(62) + " [" + joy_name(62) + "]");
    // ads: stubs de escritorio
    say("ads init " + ads_initialize());
    say("ads interstitial " + ads_load_interstitial("ca-app-pub-test/1") + " " + ads_is_interstitial_loaded() + " " + ads_show_interstitial());
    say("ads rewarded " + ads_load_rewarded("ca-app-pub-test/2") + " " + ads_is_rewarded_loaded() + " " + ads_show_rewarded());
    say("ads banner " + ads_show_banner("ca-app-pub-test/3", 0) + " " + ads_hide_banner());
    say("ads consent " + ads_check_consent() + " " + ads_show_consent_form() + " child " + ads_set_child_directed(1) + " " + ads_set_child_directed(0));
    for (i = 0; i < 3; i++) say("ads evento " + ads_poll_event()); end
    // iap: en escritorio son stubs
    say("iap init " + iap_initialize() + " evento " + iap_poll_event());
    say("iap compra " + iap_purchase("sku_test") + " consumir " + iap_consume("token_test"));
    let_me_alone();
    say("fin");
end

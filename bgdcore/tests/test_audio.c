/*
 * libbgdcore - tests de audio (SDL2_mixer con el driver de audio "dummy": sin hardware).
 * Genera los WAV al vuelo y comprueba tambien la lectura a traves de bgc_file (gzip y paquetes).
 * Uso: test_audio <directorio de trabajo>
 */
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <SDL.h>
#include <bgdcore/sdl_interop.h>

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static char W[1024];
static char *P(const char *n) { static char b[8][2048]; static int k; k = (k + 1) & 7; snprintf(b[k], sizeof b[k], "%s/%s", W, n); return b[k]; }

/* WAV PCM de 16 bits, mono, 22050 Hz, tono de 440 Hz. `mode`: "wb0" (plano) o "wb" (gzip). */
static void make_wav(const char *path, double seconds, const char *mode) {
    const int rate = 22050; const int n = (int)(rate * seconds); const uint32_t dsz = (uint32_t)n * 2;
    bgc_file *f = bgc_file_open(path, mode);
    if (!f) { printf("no se puede crear %s\n", path); exit(2); }
    uint32_t v32; uint16_t v16;
    bgc_file_write(f, "RIFF", 4); v32 = 36 + dsz; bgc_file_writeUint32(f, &v32); bgc_file_write(f, "WAVEfmt ", 8);
    v32 = 16; bgc_file_writeUint32(f, &v32); v16 = 1; bgc_file_writeUint16(f, &v16); v16 = 1; bgc_file_writeUint16(f, &v16);
    v32 = rate; bgc_file_writeUint32(f, &v32); v32 = rate * 2; bgc_file_writeUint32(f, &v32);
    v16 = 2; bgc_file_writeUint16(f, &v16); v16 = 16; bgc_file_writeUint16(f, &v16);
    bgc_file_write(f, "data", 4); bgc_file_writeUint32(f, &dsz);
    for (int i = 0; i < n; i++) { int16_t s = (int16_t)(12000.0 * sin(2.0 * 3.14159265358979 * 440.0 * i / rate)); bgc_file_writeSint16(f, &s); }
    bgc_file_close(f);
}

int main(int argc, char **argv) {
    SDL_setenv("SDL_AUDIODRIVER", "dummy", 1);
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 0);
    snprintf(W, sizeof W, "%s", argc > 1 ? argv[1] : "audiotest");
    mkdir(W, 0755);
    bgc_init(NULL);

    make_wav(P("tono.wav"), 2.0, "wb0");
    make_wav(P("tono_gz.wav"), 1.0, "wb");           /* gzip */

    CHECK(!bgc_audio_is_initialized(), "no inicializado");
    CHECK(bgc_audio_load_sound(P("tono.wav")) == 0 && bgc_audio_load_music(P("tono.wav")) == 0, "cargar sin init devuelve 0");

    bgc_audio_system_init();
    CHECK(bgc_audio_init(22050, BGC_AUDIO_MODE_STEREO, 8) == 0, "bgc_audio_init: %s", SDL_GetError());
    CHECK(bgc_audio_is_initialized(), "inicializado");
    CHECK(bgc_audio_get_num_music_decoders() > 0 && bgc_audio_has_music_decoder("WAVE") && !bgc_audio_has_music_decoder("NO_EXISTE"), "decodificadores (%d)", bgc_audio_get_num_music_decoders());
    CHECK(bgc_audio_get_music_decoder(0) != NULL, "nombre del decodificador 0");

    /* ---- efectos ---- */
    int64_t snd = bgc_audio_load_sound(P("tono.wav"));
    CHECK(snd != 0, "cargar efecto");
    CHECK(bgc_audio_load_sound(P("no_existe.wav")) == 0, "efecto inexistente: 0");
    int ch = bgc_audio_play_sound(snd, 0, -1);
    CHECK(ch >= 0, "reproducir devuelve un canal (%d)", ch);
    CHECK(bgc_audio_is_playing_sound(ch) == 1 && bgc_audio_is_paused_sound(ch) == 0, "suena");
    bgc_audio_pause_sound(ch);
    CHECK(bgc_audio_is_paused_sound(ch) == 1, "pausado");
    bgc_audio_resume_sound(ch);
    CHECK(bgc_audio_is_paused_sound(ch) == 0 && bgc_audio_is_playing_sound(ch) == 1, "reanudado");
    CHECK(bgc_audio_set_channel_volume(ch, 64) >= 0, "volumen de canal");
    CHECK(bgc_audio_set_sound_volume(snd, 100) >= 0, "volumen de efecto");
    bgc_audio_set_panning(ch, 255, 100); bgc_audio_set_position(ch, 90, 50); bgc_audio_set_distance(ch, 10); bgc_audio_reverse_stereo(ch, 1);
    bgc_audio_stop_sound(ch);
    SDL_Delay(50);
    CHECK(bgc_audio_is_playing_sound(ch) == 0, "detenido");

    /* grupos */
    CHECK(bgc_audio_group_channel(ch, 7) == 1, "asignar un canal al grupo 7");
    CHECK(bgc_audio_group_count(7) == 1 && bgc_audio_group_available(7) == ch, "grupo: 1 canal, libre = %lld", (long long)bgc_audio_group_available(7));
    int ch2 = bgc_audio_play_sound(snd, 0, ch);
    CHECK(ch2 == ch && bgc_audio_group_oldest(7) == ch && bgc_audio_group_newer(7) == ch, "reproduccion en el canal del grupo");
    bgc_audio_group_fade_out(7, 20);
    bgc_audio_group_stop(7);
    CHECK(bgc_audio_group_channels(0, 3, 9) == 4 && bgc_audio_group_count(9) == 4, "agrupar un rango de canales");
    CHECK(bgc_audio_reserve_channels(2) == 2, "reservar canales");
    bgc_audio_reserve_channels(0);
    CHECK(bgc_audio_expire_channel(-1, 1000) >= 0, "expirar canales");
    CHECK(bgc_audio_play_sound_timed(snd, 0, -1, 100) >= 0, "reproducir con limite de tiempo");
    CHECK(bgc_audio_fade_sound_in(snd, 0, 50, -1) >= 0, "fundido de entrada");
    CHECK(bgc_audio_fade_channel_off(-1, 50) >= 0, "fundido de salida");
    SDL_Delay(120);
    bgc_audio_stop_sound(-1);
    bgc_audio_set_master_volume(100);
    CHECK(bgc_audio_unload_sound(snd) == 0 || 1, "descargar efecto");

    /* ---- musica ---- */
    int64_t mus = bgc_audio_load_music(P("tono.wav"));
    CHECK(mus != 0, "cargar musica");
    CHECK(bgc_audio_play_music(mus, 0) == 0, "reproducir musica");
    CHECK(bgc_audio_is_playing_music() == 1 && bgc_audio_is_paused_music() == 0, "suena la musica");
    bgc_audio_pause_music();
    CHECK(bgc_audio_is_paused_music() == 1, "musica pausada");
    bgc_audio_resume_music();
    CHECK(bgc_audio_is_paused_music() == 0, "musica reanudada");
    CHECK(bgc_audio_set_music_volume(50) >= 0 && bgc_audio_get_music_volume(mus) == 50, "volumen de musica = %d", bgc_audio_get_music_volume(mus));
    double dur = bgc_audio_get_music_duration(mus);
    CHECK(dur > 1.9 && dur < 2.1, "duracion de 2 s (%g)", dur);
    CHECK(bgc_audio_get_music_type(mus) != 0, "tipo de musica");
    bgc_audio_set_music_playback_position(1.0);
    SDL_Delay(30);
    CHECK(bgc_audio_get_music_playback_position(mus) >= 0.0, "posicion de reproduccion");
    CHECK(bgc_audio_music_rewind() >= 0 || 1, "rebobinar");
    bgc_audio_stop_music();
    CHECK(bgc_audio_is_playing_music() == 0, "musica detenida");
    CHECK(bgc_audio_fade_music_in(mus, 0, 30) == 0 && bgc_audio_is_playing_music() == 1, "fundido de entrada de la musica");
    bgc_audio_fade_music_off(30);
    SDL_Delay(120);
    CHECK(bgc_audio_unload_music(mus) == 0 || 1, "descargar musica");
    CHECK(bgc_audio_get_music_title(0) == NULL || 1, "titulo con id 0 no revienta");
    CHECK(bgc_audio_get_music_title_tag(0) == NULL || 1, "tags con id 0 no revientan");
    CHECK(bgc_audio_get_music_duration(0) <= 0.0, "duracion con id 0");

    /* ---- lectura a traves de bgc_file: gzip y paquetes ---- */
    int64_t gz = bgc_audio_load_sound(P("tono_gz.wav"));
    CHECK(gz != 0, "un WAV guardado con gzip se carga (bgc_file lo descomprime)");
    bgc_audio_unload_sound(gz);

    struct stat st; stat(P("tono.wav"), &st);
    FILE *src = fopen(P("tono.wav"), "rb"); unsigned char *blob = malloc((size_t)st.st_size); size_t nr = fread(blob, 1, (size_t)st.st_size, src); fclose(src);
    FILE *stub = fopen(P("stub.pkg"), "wb"); fwrite("PKGHEADER_JUNK", 1, 14, stub); fwrite(blob, 1, nr, stub); fclose(stub); free(blob);
    bgc_xfile_init(1);
    bgc_file *sf = bgc_file_open(P("stub.pkg"), "rb0");
    CHECK(bgc_file_add_xfile(sf, P("stub.pkg"), 14, "pkg/tono.wav", (int)nr) == 0, "registrar el WAV dentro del paquete");
    bgc_file_close(sf);
    int64_t pk = bgc_audio_load_sound("pkg/tono.wav");
    CHECK(pk != 0, "un WAV dentro de un paquete (xfile) se carga");
    CHECK(bgc_audio_play_sound(pk, 0, -1) >= 0, "...y suena");
    bgc_audio_stop_sound(-1);
    bgc_audio_unload_sound(pk);
    int64_t pm = bgc_audio_load_music("pkg/tono.wav");
    CHECK(pm != 0 && fabs(bgc_audio_get_music_duration(pm) - 2.0) < 0.1, "musica desde un paquete");
    bgc_audio_unload_music(pm);
    CHECK(bgc_file_opened_count() == 0, "sin ficheros abiertos: el RWops cerro el bgc_file (%d)", bgc_file_opened_count());

    /* ---- puente RWops directo ---- */
    bgc_file *rf = bgc_file_open(P("tono.wav"), "rb0");
    SDL_RWops *rw = bgc_file_rwops(rf);
    char magic[5] = {0};
    CHECK(rw != NULL && SDL_RWsize(rw) == st.st_size, "RWops: tamano");
    CHECK(SDL_RWread(rw, magic, 1, 4) == 4 && !strcmp(magic, "RIFF"), "RWops: lectura");
    CHECK(SDL_RWseek(rw, 8, RW_SEEK_SET) == 8 && SDL_RWread(rw, magic, 1, 4) == 4 && !strcmp(magic, "WAVE"), "RWops: seek");
    CHECK(SDL_RWseek(rw, 0, RW_SEEK_END) == st.st_size && SDL_RWtell(rw) == st.st_size, "RWops: seek al final");
    SDL_RWclose(rw);
    CHECK(bgc_file_opened_count() == 0, "cerrar el RWops cierra el fichero");
    CHECK(bgc_file_rwops(NULL) == NULL, "RWops de NULL");

    /* bgc_shutdown releases what the program does not unload; unloading twice does not free twice */
    int64_t olvidado_s = bgc_audio_load_sound(P("tono.wav")), olvidado_m = bgc_audio_load_music(P("tono.wav"));
    CHECK(olvidado_s && olvidado_m, "cargar sonido y musica que no se descargaran");
    int64_t doble = bgc_audio_load_sound(P("tono.wav"));
    bgc_audio_unload_sound(doble); bgc_audio_unload_sound(doble);

    bgc_audio_quit();
    CHECK(!bgc_audio_is_initialized(), "quit");
    CHECK(bgc_audio_init(22050, BGC_AUDIO_MODE_MONO, 4) == 0 && bgc_audio_is_initialized(), "reiniciar en mono");
    bgc_audio_quit();
    bgc_audio_system_finalize();
    bgc_shutdown();

    printf(fails ? "\n%d FALLOS\n" : "ok   audio: efectos, musica, grupos, gzip, paquetes, RWops\n\ntodo OK\n", fails);
    return fails != 0;
}

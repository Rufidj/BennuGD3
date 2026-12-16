/* Errores de ejecucion de modulo / core (bgdcore/rterror.h): bgc_rt_error_raise deja el error registrado y pendiente SIN terminar;
   quien lo trata lo limpia (ONERROR); lo que siga pendiente al acabar el frame es fatal (bgc_rt_error_flush). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <bgdcore/rterror.h>

static int fails;
#define CHECK(c) do { if (!(c)) { if (fails++ < 10) printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

int main(void) {
    /* sin error: nada pendiente, flush no hace nada */
    CHECK(!bgc_rt_error_pending());
    bgc_rt_error_flush();

    /* raise registra y marca pendiente, y devuelve 1 sin terminar */
    CHECK(bgc_rt_error_raise(BGC_ERR_OTHER, "fallo de prueba") == 1);
    CHECK(bgc_rt_error_pending());
    CHECK(bgc_rt_error_code() == BGC_ERR_OTHER);
    CHECK(strcmp(bgc_rt_error_message(), "fallo de prueba") == 0);

    /* quien lo trata lo limpia: el codigo y el mensaje siguen disponibles para ERROR_CODE() / ERROR_MESSAGE() */
    bgc_rt_error_clear_pending();
    CHECK(!bgc_rt_error_pending());
    CHECK(bgc_rt_error_code() == BGC_ERR_OTHER);
    bgc_rt_error_flush();                       /* ya tratado: no termina */

    /* mensaje largo: se recorta sin desbordar */
    {
        char big[1000]; memset(big, 'x', sizeof big - 1); big[sizeof big - 1] = 0;
        bgc_rt_error_raise(BGC_ERR_UNKNOWN, big);
        CHECK(strlen(bgc_rt_error_message()) < 256);
        CHECK(bgc_rt_error_code() == BGC_ERR_UNKNOWN);
        bgc_rt_error_clear_pending();
    }

    /* un error sin tratar es fatal al hacer flush: mensaje por stderr y salida 0 (como el resto de errores de ejecucion) */
    {
        int pe[2]; CHECK(pipe(pe) == 0);
        pid_t pid = fork();
        if (pid == 0) {
            dup2(pe[1], 2); close(pe[0]); close(pe[1]);
            bgc_rt_error_raise(BGC_ERR_OTHER, "sin tratar");
            bgc_rt_error_flush();
            _exit(77);                          /* no debe llegar */
        }
        close(pe[1]);
        char buf[256] = { 0 }; ssize_t n = read(pe[0], buf, sizeof buf - 1); (void) n; close(pe[0]);
        int st = 0; waitpid(pid, &st, 0);
        CHECK(WIFEXITED(st) && WEXITSTATUS(st) == 0);
        CHECK(strstr(buf, "Runtime error") && strstr(buf, "sin tratar"));
    }

    if (fails) { printf("%d fallos\n", fails); return 1; }
    printf("rterror: OK\n");
    return 0;
}

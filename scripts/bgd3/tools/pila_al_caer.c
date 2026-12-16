#include <execinfo.h>
#include <signal.h>
#include <unistd.h>
static void h(int s) { void *f[32]; int n = backtrace(f, 32); write(2, "=== PILA ===\n", 13); backtrace_symbols_fd(f, n, 2); signal(s, SIG_DFL); raise(s); }
__attribute__((constructor)) static void ini(void) { void *f[2]; backtrace(f, 2); signal(SIGABRT, h); signal(SIGSEGV, h); }

/* libbgdcore - utilidades sueltas. Port de libmod_misc/m_rand.c y m_mem.c de BGD2. */
#include <stdlib.h>
#if defined(_WIN32)
#include <windows.h>
#elif defined(__linux__)
#include <sys/sysinfo.h>
#endif
#include <bgdcore/util.h>

void bgc_rand_seed(int64_t seed) { srand((unsigned)seed); }

int64_t bgc_rand_range(int64_t a, int64_t b) {
    int64_t lo = a < b ? a : b, hi = a > b ? a : b, span = hi - lo + 1;
    if (span > RAND_MAX) return (int64_t)(lo + rand() * (((double)span) / RAND_MAX));   /* se suma antes de truncar */
    return lo + rand() % span;
}

void bgc_mem_set16(void *dst, uint16_t value, size_t count) {
    uint16_t *p = (uint16_t *)dst;
    while (count--) *p++ = value;
}

void bgc_mem_set32(void *dst, uint32_t value, size_t count) {
    uint32_t *p = (uint32_t *)dst;
    while (count--) *p++ = value;
}

void bgc_mem_set64(void *dst, uint64_t value, size_t count) {
    uint64_t *p = (uint64_t *)dst;
    while (count--) *p++ = value;
}

static int64_t memory(int total) {
#if defined(_WIN32)
    MEMORYSTATUSEX m;
    m.dwLength = sizeof m;
    if (!GlobalMemoryStatusEx(&m)) return -1;
    return (int64_t)(total ? m.ullTotalPhys : m.ullAvailPhys);
#elif defined(__linux__)
    struct sysinfo s;
    if (sysinfo(&s) == -1) return -1;
    return (int64_t)(total ? s.totalram : s.freeram) * (s.mem_unit ? s.mem_unit : 1);
#else
    (void)total;
    return 0;
#endif
}

int64_t bgc_memory_free(void)  { return memory(0); }
int64_t bgc_memory_total(void) { return memory(1); }

#ifdef __ANDROID__
#include <android/log.h>
/* say() del programa nativo: stdout no llega a logcat */
__attribute__((visibility("default"))) void bgc_log_line(const char *s) { __android_log_print(ANDROID_LOG_INFO, "bgd3", "%s", s); }
#endif

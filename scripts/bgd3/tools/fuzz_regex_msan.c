#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bgdcore/regex.h>
static unsigned long long s = 1;
static unsigned rnd(void) { s = s * 6364136223846793005ULL + 1442695040888963407ULL; return (unsigned)(s >> 33); }
int main(int argc, char **argv) {
    static const char *frag[] = { "a","b","c",".","*","+","?","|","(",")","[ab]","[^a]","^","$","\\1","{2}","{1,2}","\\(","\\)","x" };
    static const unsigned long syns[] = { 0x3e081, 0x3b2dc, 0x302c6, 0x3e08c };
    if (argc > 1) s = strtoull(argv[1], 0, 10);
    for (int it = 0; it < 400000; it++) {
        char pat[64] = ""; int n = 1 + rnd() % 8;
        for (int k = 0; k < n; k++) strcat(pat, frag[rnd() % 20]);
        char str[16]; int l = rnd() % 9; for (int k = 0; k < l; k++) str[k] = "abcx"[rnd() % 4]; str[l] = 0;
        struct bgc_re_pattern_buffer pb; struct bgc_re_registers re; int st[16], en[16];
        memset(&pb, 0, sizeof pb); memset(&re, 0, sizeof re);
        pb.buffer = malloc(4096); pb.allocated = 4096; pb.fastmap = malloc(256); pb.regs_allocated = BGC_REGS_FIXED;
        re.num_regs = 16; re.start = st; re.end = en;
        bgc_re_syntax_options = syns[rnd() % 4];
        fprintf(stderr, "\r%lu [%s] [%s]        ", (unsigned long)bgc_re_syntax_options, pat, str);
        if (!bgc_re_compile_pattern(pat, strlen(pat), &pb)) bgc_re_search(&pb, str, strlen(str), 0, strlen(str), &re);
        free(pb.buffer); free(pb.fastmap);
    }
    puts("sin avisos");
    return 0;
}

/*
 * libbgdcore - REGEX, REGEX_REPLACE, SPLIT y JOIN sobre el motor de regex.c (ver bgdcore/strregex.h).
 * Portado de bgdmodules/libmod_misc/m_regex.c: mismo algoritmo y mismos resultados que BGD2.
 */
#include <stdlib.h>
#include <string.h>
#include <bgdcore/regex.h>
#include <bgdcore/strregex.h>

#define NREGS BGC_REGEX_MAX_GROUPS

typedef struct {
    struct bgc_re_pattern_buffer pb;
    struct bgc_re_registers re;
    int start[NREGS], end[NREGS];
} compiled;

/* Compila con los recursos preasignados como hacia BGD2. num_regs: registros que el motor debe rellenar. */
static int compile(compiled *c, const char *pattern, bgc_reg_syntax_t syntax, int num_regs) {
    memset(c, 0, sizeof *c);
    c->pb.buffer = malloc(4096);
    c->pb.allocated = 4096;
    c->pb.fastmap = malloc(256);
    c->pb.regs_allocated = BGC_REGS_FIXED;
    c->re.num_regs = num_regs;
    c->re.start = c->start;
    c->re.end = c->end;
    bgc_re_syntax_options = syntax;
    return bgc_re_compile_pattern(pattern, (int)strlen(pattern), &c->pb) == NULL;
}

static void release(compiled *c) {
    /*
     * bgc_re_compile_pattern() leaves regs_allocated as UNALLOCATED: the engine allocates start/end on every
     * successful search, so they are released here. c->start/c->end are not.
     */
    if (c->re.start != c->start) free(c->re.start);
    if (c->re.end != c->end) free(c->re.end);
    free(c->pb.buffer);
    free(c->pb.fastmap);
}

static void fill_groups(bgc_regex_groups *g, const compiled *c) {
    int n;
    if (!g) return;
    g->count = 0;
    for (n = 0; n < NREGS && (size_t)n <= c->pb.re_nsub; n++) {
        g->start[n] = c->re.start[n];
        g->end[n] = c->re.end[n];
        g->count++;
    }
}

int bgc_regex_search(const char *pattern, const char *str, bgc_regex_groups *groups) {
    compiled c;
    int result = -1;
    if (groups) groups->count = 0;
    if (compile(&c, pattern, BGC_RE_SYNTAX_POSIX_MINIMAL_EXTENDED | BGC_REG_ICASE, NREGS)) {
        result = bgc_re_search(&c.pb, str, (int)strlen(str), 0, (int)strlen(str), &c.re);
        if (result != -1) fill_groups(groups, &c);
    }
    release(&c);
    return result;
}

char *bgc_regex_replace(const char *reg, const char *str, const char *rep, bgc_regex_groups *first) {
    unsigned str_len = (unsigned)strlen(str), rep_len = (unsigned)strlen(rep);
    int fixed_replacement = strchr(rep, '\\') ? 0 : 1;
    compiled c;
    unsigned startpos = 0, nextpos;
    char *result = malloc(128);
    unsigned result_allocated = 128;

    if (first) first->count = 0;
    if (!result) return NULL;
    *result = 0;

    if (compile(&c, reg, BGC_RE_SYNTAX_POSIX_MINIMAL_EXTENDED, 0)) {
        int filled = 0;
        startpos = 0;
        while (startpos < str_len) {
            char *replacement;
            unsigned replacement_len;

            nextpos = (unsigned)bgc_re_search(&c.pb, str, (int)str_len, (int)startpos, (int)(str_len - startpos), &c.re);
            if ((int)nextpos < 0) break;

            if (!filled) {
                filled = 1;
                fill_groups(first, &c);
            }

            if (fixed_replacement == 0) {
                int total_length = (int)rep_len;
                const char *bptr;
                const char *ptr;

                ptr = strchr(rep, '\\');
                while (ptr) {
                    if (ptr[1] >= '0' && ptr[1] <= '9')
                        total_length += c.re.end[ptr[1] - '0'] - c.re.start[ptr[1] - '0'] - 2;
                    ptr = strchr(ptr + 1, '\\');
                }

                replacement = calloc((size_t)total_length + 1, 1);
                if (!replacement) { free(result); release(&c); return NULL; }

                bptr = rep;
                ptr = strchr(rep, '\\');
                while (ptr) {
                    if (ptr[1] >= '0' && ptr[1] <= '9') {
                        strncpy(replacement + strlen(replacement), bptr, (size_t)(ptr - bptr));
                        strncpy(replacement + strlen(replacement), str + c.re.start[ptr[1] - '0'],
                                (size_t)(c.re.end[ptr[1] - '0'] - c.re.start[ptr[1] - '0']));
                        bptr = ptr + 2;
                    }
                    ptr = strchr(ptr + 1, '\\');
                }
                strcat(replacement, bptr);
                replacement_len = (unsigned)strlen(replacement);
            } else {
                replacement = (char *)rep;
                replacement_len = rep_len;
            }

            if (result_allocated < strlen(result) + (nextpos - startpos) + 1 + replacement_len) {
                char *r;
                result_allocated += ((nextpos - startpos + 1 + replacement_len) & ~127u) + 128;
                r = realloc(result, result_allocated);
                if (!r) { if (fixed_replacement == 0) free(replacement); free(result); release(&c); return NULL; }
                result = r;
            }
            result[strlen(result) + (nextpos - startpos)] = 0;
            memcpy(result + strlen(result), str + startpos, nextpos - startpos);
            strcat(result, replacement);

            if (fixed_replacement == 0) free(replacement);

            startpos = nextpos + (unsigned)bgc_re_match(&c.pb, str, (int)str_len, (int)nextpos, 0);
            if (startpos < nextpos) break;
            if (startpos == nextpos) startpos++;
        }
    }

    nextpos = str_len;
    if (result_allocated < strlen(result) + (nextpos - startpos) + 1) {
        char *r;
        result_allocated += ((nextpos - startpos + 1) & ~127u) + 128;
        r = realloc(result, result_allocated);
        if (!r) { free(result); release(&c); return NULL; }
        result = r;
    }
    result[strlen(result) + (nextpos - startpos)] = 0;
    memcpy(result + strlen(result), str + startpos, nextpos - startpos);

    release(&c);
    return result;
}

int bgc_regex_split(const char *reg, const char *str, bgc_regex_piece *out, int max) {
    compiled c;
    int count = 0;
    int slen = (int)strlen(str);

    if (compile(&c, reg, BGC_RE_SYNTAX_POSIX_MINIMAL_EXTENDED, NREGS)) {
        int lastpos = 0;

        for (;;) {
            int pos = bgc_re_search(&c.pb, str, slen, lastpos, slen, &c.re);
            if (pos == -1) break;
            out->start = lastpos; out->len = pos - lastpos;
            out++;
            count++;
            max--;
            if (max == 0) break;
            lastpos = pos + bgc_re_match(&c.pb, str, slen, pos, 0);
            if (lastpos < pos) break;
            if (lastpos == pos) lastpos++;
        }
        if (max > 0) {
            /* lastpos may be past the end: the last piece is then empty */
            if (lastpos > slen) lastpos = slen;
            out->start = lastpos; out->len = slen - lastpos;
            count++;
        }
    }
    release(&c);
    return count;
}

char *bgc_regex_join(const char *sep, const char *const *items, int64_t count) {
    size_t sep_len = strlen(sep), total = 0;
    int64_t n;
    char *buffer, *ptr;

    for (n = 0; n < count; n++) {
        total += strlen(items[n]);
        if (n < count - 1) total += sep_len;
    }
    buffer = malloc(total + 1);
    if (!buffer) return NULL;
    ptr = buffer;
    for (n = 0; n < count; n++) {
        size_t l = strlen(items[n]);
        memcpy(ptr, items[n], l);
        ptr += l;
        if (n < count - 1) { memcpy(ptr, sep, sep_len); ptr += sep_len; }
    }
    *ptr = 0;
    return buffer;
}

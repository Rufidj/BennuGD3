/*
 * libbgdcore - utilidades de texto. Portado de bgdapps/bgdrtm/strings.c de BGD2 (mismos resultados).
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <bgdcore/text.h>
#include <bgdcore/xctype.h>

static char *copy(const char *s) {
    size_t n = strlen(s) + 1;
    char *r = (char *)malloc(n);
    if (r) memcpy(r, s, n);
    return r;
}

char *bgc_text_substr(const char *s, int first, int len) {
    int rlen = (int)strlen(s);
    char *r;

    if (first < 0) {
        first = rlen + first;
        if (first < 0) first = 0;
    } else if (first > rlen - 1) return copy("");

    if (len < 0) {
        len = (rlen - first) + (len + 1);
        if (len < 1) return copy("");
    }
    if (first + len > rlen) len = rlen - first;

    r = (char *)malloc((size_t)len + 1);
    if (!r) return NULL;
    memcpy(r, s + first, (size_t)len);
    r[len] = '\0';
    return r;
}

int64_t bgc_text_find(const char *s, const char *needle, int first) {
    const unsigned char *str1 = (const unsigned char *)s, *str2 = (const unsigned char *)needle;
    const unsigned char *p = str1, *p1, *p2;

    if (first < 0) {
        first += (int)strlen(s);
        if (first < 0) return -1;
        str1 += first;
    } else {
        while (first-- && *str1) str1++;      /* sin strlen */
        if (!*str1) return -1;
    }

    while (*str1) {
        if (*str1 == *str2) {
            p1 = str1 + 1;
            p2 = str2 + 1;
            while (*p1 && *p2 && *p1 == *p2) { p1++; p2++; }
            if (!*p2) return str1 - p;
        }
        str1++;
    }
    return -1;
}

int64_t bgc_text_rfind(const char *s, const char *needle, int first) {
    const unsigned char *str1 = (const unsigned char *)s, *str2 = (const unsigned char *)needle;
    int64_t len_str1 = (int64_t)strlen(s), len_str2 = (int64_t)strlen(needle);
    const unsigned char *p, *p1, *p2;

    if (first < 0) first = -(first + 1);
    else if (first < len_str2) first = (int)(len_str1 - len_str2);
    else first = (int)(len_str1 - first);

    if (first < 0) return -1;

    p = str1 + first;
    while (p >= str1) {
        if (*p == *str2) {
            p1 = p + 1;
            p2 = str2 + 1;
            while (*p1 && *p2 && *p1 == *p2) { p1++; p2++; }
            if (!*p2) return p - str1;
        }
        p--;
    }
    return -1;
}

char *bgc_text_upper(const char *s) {
    char *base = (char *)malloc(strlen(s) + 1), *ptr = base;
    if (!base) return NULL;
    for (; *s; ptr++, s++) *ptr = (char)BGC_TOUPPER(*s);
    *ptr = '\0';
    return base;
}

char *bgc_text_lower(const char *s) {
    char *base = (char *)malloc(strlen(s) + 1), *ptr = base;
    if (!base) return NULL;
    for (; *s; ptr++, s++) *ptr = (char)BGC_TOLOWER(*s);
    *ptr = '\0';
    return base;
}

char *bgc_text_strip(const char *s) {
    char *base = copy(s), *ptr = base;
    if (!base) return NULL;
    while (*s == ' ' || *s == '\n' || *s == '\r' || *s == '\t') s++;
    while (*s) *ptr++ = *s++;
    while (ptr > base && (ptr[-1] == ' ' || ptr[-1] == '\n' || ptr[-1] == '\r' || ptr[-1] == '\t')) ptr--;
    *ptr = '\0';
    return base;
}

char *bgc_text_format(double number, int dec, char point, char thousands) {
    char *str, *s, *t, *p;
    int c, neg;
    /* size depends on the number: huge values with thousands separators are long */
    int need = (dec == -1 ? snprintf(NULL, 0, "%f", number) : snprintf(NULL, 0, "%.*f", dec, number)) + 1;

    if (need < 1) return NULL;
    str = (char *)malloc((size_t)need + (size_t)need / 3 + 2);
    if (!str) return NULL;
    s = str;

    if (dec == -1) s += sprintf(str, "%f", number);
    else           s += sprintf(str, "%.*f", dec, number);

    neg = (*str == '-') ? 1 : 0;

    if (dec) {
        p = str;
        while (*p && *p != '.') p++;
        if (*p) *p = point;
    } else {
        p = s;
    }
    /* p = donde esta la coma decimal, s = donde esta el '\0' */

    if (thousands) t = s + (p - (str + neg) - 1) / 3;
    else           t = s;

    c = 0;
    while (s >= str) {
        if (isdigit((unsigned char)*s) && s < p) {
            if (c == 3) {
                *t-- = thousands;
                c = 0;
                continue;
            } else c++;
        }
        *t-- = *s--;
    }
    return str;
}

int bgc_text_casecmp(const char *a, const char *b) {
    const unsigned char *str1 = (const unsigned char *)a, *str2 = (const unsigned char *)b;
    while (*str1 || *str2) {
        if (BGC_TOUPPER(*str1) != BGC_TOUPPER(*str2)) return BGC_TOUPPER(*str1) - BGC_TOUPPER(*str2);
        str1++;
        str2++;
    }
    return 0;
}

char *bgc_text_pad(const char *s, int total, int align) {
    int len = (int)strlen(s), spaces = 0;
    char *str;

    if (len < total) spaces = total - len;
    if (!spaces) return copy(s);

    str = (char *)malloc((size_t)total + 1);
    if (!str) return NULL;
    if (!align) {
        memset(str, ' ', (size_t)spaces);
        strcpy(str + spaces, s);
    } else {
        strcpy(str, s);
        memset(str + len, ' ', (size_t)spaces);
        str[total] = '\0';
    }
    return str;
}

const char *bgc_text_tok(const char *s, const char *delimiters) {
    static char *str = NULL;

    if (s) {
        free(str);
        str = copy(s);
        if (!str) return NULL;
        return strtok(str, delimiters);
    }
    return strtok(NULL, delimiters);
}

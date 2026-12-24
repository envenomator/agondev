#ifndef AGON_INPUT_FORMAT_H
#define AGON_INPUT_FORMAT_H
#include <stdarg.h>
#include <stdio.h>
struct fmt_type {
    int width;
    char size, type;
    int suppress, invert;
    const char *begin, *end;
};
extern FILE *fp_fscanf;
int _u_scan(FILE *, const char *, const char *, va_list);
const char *_u_sscan(const char *, struct fmt_type *);
static inline int scan_member(const struct fmt_type *s, int c) {
    const char *p = s->begin;
    while (p < s->end) {
        unsigned char low = *p++, high = low;
        if (s->end - p >= 2 && *p == '-') {
            high = p[1];
            p += 2;
        }
        if (c >= low && c <= high)
            return !s->invert;
    }
    return s->invert;
}
#endif

#include "format.h"
#include <limits.h>
#include <ctype.h>
#include <string.h>

// Parse one directive after the percent sign.
const char *_u_sscan(const char *p, struct fmt_type *s) {
    *s = (struct fmt_type){0};
    if (*p == '*') {
        s->suppress = 1;
        p++;
    }
    while (isdigit((unsigned char)*p)) {
        int digit = *p++ - '0';
        if (s->width > (INT_MAX - digit) / 10)
            return NULL;
        s->width = s->width * 10 + digit;
    }
    if (*p && strchr("hlLjzt", *p)) {
        s->size = *p++;
        if (s->size == 'h' && *p == 'h') {
            s->size = 'H';
            p++;
        }
        if (s->size == 'l' && *p == 'l') {
            s->size = 'q';
            p++;
        }
    }
    if (!*p)
        return NULL;
    s->type = *p++;
    if (!s->width)
        s->width = s->type == 'c' ? 1 : INT_MAX;
    if (s->type == '[') {
        if (*p == '^') {
            s->invert = 1;
            p++;
        }
        s->begin = p;
        if (*p == ']')
            p++;
        while (*p && *p != ']')
            p++;
        if (!*p)
            return NULL;
        s->end = p++;
    }
    return p;
}

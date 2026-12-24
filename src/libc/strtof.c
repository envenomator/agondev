#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <string.h>

static int digit(unsigned char c) {
    if (isdigit(c))
        return c - '0';
    c = tolower(c);
    return c >= 'a' && c <= 'f' ? c - 'a' + 10 : 16;
}
static int prefix(const char *p, const char *word) {
    while (*word)
        if ((*p++ | 32) != *word++)
            return 0;
    return 1;
}
float strtof(const char *start, char **end) {
    const char *p = start;
    if (end)
        *end = (char *)start;
    while (isspace((unsigned char)*p))
        p++;
    int neg = *p == '-';
    if (neg || *p == '+')
        p++;
    float result = 0;
    if (prefix(p, "inf")) {
        p += 3;
        if (prefix(p, "inity"))
            p += 5;
        result = INFINITY;
    } else if (prefix(p, "nan")) {
        p += 3;
        if (*p == '(') {
            const char *q = p + 1;
            while (isalnum((unsigned char)*q) || *q == '_')
                q++;
            if (*q == ')')
                p = q + 1;
        }
        result = NAN;
    } else {
        int hex = p[0] == '0' && (p[1] == 'x' || p[1] == 'X') &&
                  (digit(p[2]) < 16 || (p[2] == '.' && digit(p[3]) < 16));
        if (hex)
            p += 2;
        int base = hex ? 16 : 10, point = 0, any = 0;
        long scale = 0;
        unsigned long mant = 0;
        for (;; p++) {
            if (*p == '.' && !point) {
                point = 1;
                continue;
            }
            int d = digit(*p);
            if (d >= base)
                break;
            any = 1;
            scale -= point;
            if (mant < 0x1000000UL)
                mant = mant * base + d;
            else
                scale++;
        }
        if (!any)
            return 0;
        if (hex)
            scale *= 4;
        if (tolower((unsigned char)*p) == (hex ? 'p' : 'e')) {
            const char *q = p + 1;
            int minus = *q == '-';
            if (minus || *q == '+')
                q++;
            if (isdigit((unsigned char)*q)) {
                long e = 0;
                do {
                    if (e < 100000000L)
                        e = e * 10 + (*q - '0');
                    q++;
                } while (isdigit((unsigned char)*q));
                scale += minus ? -e : e;
                p = q;
            }
        }
        result = (float)mant;
        if (mant) {
            if (hex)
                result = ldexpf(result, scale > 256 ? 256 : scale < -256 ? -256 : (int)scale);
            else {
                while (scale >= 8 && result < INFINITY) {
                    result *= 1e8f;
                    scale -= 8;
                }
                while (scale <= -8 && result != 0) {
                    result /= 1e8f;
                    scale += 8;
                }
                while (scale > 0 && result < INFINITY) {
                    result *= 10;
                    scale--;
                }
                while (scale < 0 && result != 0) {
                    result /= 10;
                    scale++;
                }
            }
            if (result == INFINITY || result < 0x1p-126f)
                errno = ERANGE;
        }
    }
    if (end)
        *end = (char *)p;
    return neg ? -result : result;
}

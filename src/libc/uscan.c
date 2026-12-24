#include "format.h"
#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

FILE *fp_fscanf;
#define STORE(T) (*va_arg(args, T *) = (T)value)
#define NUMBER(T)                                                                            \
    do {                                                                                     \
        switch (s.size) {                                                                    \
        case 'H':                                                                            \
            STORE(T char);                                                                   \
            break;                                                                           \
        case 'h':                                                                            \
            STORE(T short);                                                                  \
            break;                                                                           \
        case 'l':                                                                            \
            STORE(T long);                                                                   \
            break;                                                                           \
        case 'j':                                                                            \
        case 'q':                                                                            \
            STORE(T long long);                                                              \
            break;                                                                           \
        default:                                                                             \
            STORE(T int);                                                                    \
        }                                                                                    \
    } while (0)

int _u_scan(FILE *stream, const char *src, const char *fmt, va_list args) {
    int c = EOF, count = 0, used = 0, failed = 0, read_ahead = 0;
    fp_fscanf = stream;
#define PEEK()                                                                               \
    (read_ahead                                                                              \
         ? c                                                                                 \
         : (read_ahead = 1, c = src ? (*src ? (unsigned char)*src : EOF) : fgetc(stream)))
#define NEXT()                                                                               \
    do {                                                                                     \
        if (src)                                                                             \
            src++;                                                                           \
        used++;                                                                              \
        read_ahead = 0;                                                                      \
    } while (0)
#define SPACE()                                                                              \
    while (isspace(PEEK()))                                                                  \
    NEXT()
    while (*fmt) {
        if (isspace((unsigned char)*fmt)) {
            fmt++;
            SPACE();
            continue;
        }
        if (*fmt != '%' || fmt[1] == '%') {
            if (*fmt == '%')
                fmt++;
            if (PEEK() == EOF) {
                failed = 1;
                break;
            }
            if (c != (unsigned char)*fmt)
                break;
            fmt++;
            NEXT();
            continue;
        }
        struct fmt_type s;
        fmt = _u_sscan(fmt + 1, &s);
        if (!fmt)
            break;
        char t = s.type;
        if (t == 'n') {
            int value = used;
            if (!s.suppress)
                NUMBER(signed);
            continue;
        }
        if (t != 'c' && t != '[') {
            SPACE();
        }
        if (PEEK() == EOF) {
            failed = 1;
            break;
        }
        if (t == 's' || t == 'c' || t == '[') {
            char *out = s.suppress ? NULL : va_arg(args, char *);
            int n = 0;
            while (n < s.width && PEEK() != EOF) {
                if ((t == 's' && isspace(c)) || (t == '[' && !scan_member(&s, c)))
                    break;
                if (out)
                    out[n] = c;
                ++n;
                NEXT();
            }
            if (!n)
                break;
            if (out && t != 'c')
                out[n] = 0;
        } else {
            int floating = strchr("aAeEfFgG", t) != NULL;
            if (!floating && !strchr("diuoxXbp", t))
                break;
            int base = t == 'o'                           ? 8
                       : t == 'b'                         ? 2
                       : t == 'x' || t == 'X' || t == 'p' ? 16
                                                          : 10;
            char token[128];
            const char *number = src;
            if (src) {
                // Unlimited string fields can be parsed in place. Bound explicit
                // widths without writing a terminator into the caller's string.
                if (s.width != INT_MAX) {
                    int n = 0;
                    while (n < s.width && n < (int)sizeof token - 1 && src[n]) {
                        token[n] = src[n];
                        ++n;
                    }
                    token[n] = 0;
                    number = token;
                }
            } else {
                int n = 0, point = 0, exponent = 0, sign = 1, first = 0;
                while (n < s.width && n < (int)sizeof token - 1 && PEEK() != EOF) {
                    int ch = tolower(c);
                    if (sign && (ch == '-' || ch == '+')) {
                        first = n + 1;
                        sign = 0;
                    } else if (n == first + 1 && token[first] == '0' && ch == 'x' &&
                               (base == 16 || t == 'i' || floating) && !exponent) {
                        base = 16;
                        sign = 0;
                    } else if (floating && !exponent && ch == (base == 16 ? 'p' : 'e')) {
                        exponent = 1;
                        sign = 1;
                        base = 10;
                    } else if (floating && !point && !exponent && ch == '.') {
                        point = 1;
                        sign = 0;
                    } else if ((ch >= '0' && ch <= '9' && ch - '0' < base) ||
                               (base == 16 && ch >= 'a' && ch <= 'f')) {
                        if (t == 'i' && n == first && ch == '0')
                            base = 8;
                        sign = 0;
                    } else
                        break;
                    token[n++] = c;
                    NEXT();
                }
                token[n] = 0;
                number = token;
            }
            char *end;
            if (floating) {
                if (s.size == 'L') {
                    long double value = strtold(number, &end);
                    if (end == number) break;
                    if (!s.suppress) STORE(long double);
                } else if (s.size == 'l') {
                    double value = strtod(number, &end);
                    if (end == number) break;
                    if (!s.suppress) STORE(double);
                } else {
                    float value = strtof(number, &end);
                    if (end == number) break;
                    if (!s.suppress) STORE(float);
                }
            } else if (t == 'd' || t == 'i') {
                long long value = strtoll(number, &end, t == 'i' ? 0 : 10);
                if (end == number)
                    break;
                if (!s.suppress)
                    NUMBER(signed);
            } else {
                unsigned long long value = strtoull(number, &end, base);
                if (end == number)
                    break;
                if (!s.suppress) {
                    if (t == 'p')
                        *va_arg(args, void **) = (void *)(uintptr_t)value;
                    else
                        NUMBER(unsigned);
                }
            }
            if (src) {
                used += end - number;
                src += end - number;
                read_ahead = 0;
            }
        }
        if (!s.suppress)
            count++;
    }
    if (!src && read_ahead && c != EOF)
        ungetc(c, stream);
    return failed && !count ? EOF : count;
}

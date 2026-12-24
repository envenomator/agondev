#include "format.h"
int scanf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int n = _u_scan(stdin, NULL, fmt, args);
    va_end(args);
    return n;
}

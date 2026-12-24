#include "format.h"

int vsscanf(const char *input, const char *fmt, va_list args) {
    return _u_scan(NULL, input, fmt, args);
}

int sscanf(const char *input, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int count = vsscanf(input, fmt, args);
    va_end(args);
    return count;
}

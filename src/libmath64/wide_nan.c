#include "fdlibm.h"

long double nanl(const char * x)
{
    (void)x; return __builtin_nanl("");
}

double nan(const char *) __attribute__((alias("nanl")));

#include "fdlibm.h"

long long llrintl(long double x)
{
    return (long long)rintl(x);
}

long long llrint(double) __attribute__((alias("llrintl")));

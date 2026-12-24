#include "fdlibm.h"

long long llroundl(long double x)
{
    return (long long)roundl(x);
}

long long llround(double) __attribute__((alias("llroundl")));

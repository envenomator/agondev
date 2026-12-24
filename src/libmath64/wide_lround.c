#include "fdlibm.h"

long lroundl(long double x)
{
    return (long)roundl(x);
}

long lround(double) __attribute__((alias("lroundl")));

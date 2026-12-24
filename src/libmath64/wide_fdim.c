#include "fdlibm.h"

long double fdiml(long double x, long double y)
{
    if (isnan(x)||isnan(y)) return x+y;
    return x>y ? x-y : 0;
}

double fdim(double, double) __attribute__((alias("fdiml")));

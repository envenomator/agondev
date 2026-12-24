#include "fdlibm.h"

long double fmaxl(long double x, long double y)
{
    if (isnan(x)) return y;
    if (isnan(y)) return x;
    if (x==0 && y==0) return signbit(x) ? y : x;
    return x>y ? x : y;
}

double fmax(double, double) __attribute__((alias("fmaxl")));

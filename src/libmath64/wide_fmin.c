#include "fdlibm.h"

long double fminl(long double x, long double y)
{
    if (isnan(x)) return y;
    if (isnan(y)) return x;
    if (x==0 && y==0) return signbit(x) ? x : y;
    return x<y ? x : y;
}

double fmin(double, double) __attribute__((alias("fminl")));

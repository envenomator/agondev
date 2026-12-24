#include "fdlibm.h"

long double exp2l(long double x)
{
    if (x>=-1074 && x<=1023 && truncl(x)==x) return ldexpl(1,(int)x);
    return powl(2,x);
}

double exp2(double) __attribute__((alias("exp2l")));

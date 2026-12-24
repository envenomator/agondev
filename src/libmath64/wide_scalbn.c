#include "fdlibm.h"

long double scalbnl(long double x, int y)
{
    return ldexpl(x,y);
}

double scalbn(double, int) __attribute__((alias("scalbnl")));

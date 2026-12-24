#include "fdlibm.h"

long double scalblnl(long double x, long y)
{
    return ldexpl(x,y>2200 ? 2200 : y< -2200 ? -2200 : (int)y);
}

double scalbln(double, long) __attribute__((alias("scalblnl")));

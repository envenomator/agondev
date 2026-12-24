#include "fdlibm.h"

long double ldexpl(long double x, int y)
{
    /* Bound work and keep intermediate significands normal. */
    if (y>2200) y=2200;
    if (y< -2200) y=-2200;
    while (y>1023) { x*=0x1p1023L; y-=1023; }
    while (y< -1022) { x*=0x1p-969L; y+=969; }
    return x*(Wide){.bits=(uint64_t)(y+1023)<<52}.f;
}

double ldexp(double, int) __attribute__((alias("ldexpl")));

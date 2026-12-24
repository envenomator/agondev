#include "fdlibm.h"

long double fabsl(long double x)
{
    return (Wide){.bits=(Wide){.f=x}.bits & 0x7fffffffffffffffULL}.f;
}

double fabs(double) __attribute__((alias("fabsl")));

#include "fdlibm.h"

long double remainderl(long double x, long double y)
{
    return (Wide){.bits=f64_rem((Wide){.f=x}.bits, (Wide){.f=y}.bits)}.f;
}

double remainder(double, double) __attribute__((alias("remainderl")));

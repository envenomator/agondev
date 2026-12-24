#include "fdlibm.h"

long double floorl(long double x)
{
    return (Wide){.bits=f64_roundToInt((Wide){.f=x}.bits, softfloat_round_min, false)}.f;
}

double floor(double) __attribute__((alias("floorl")));

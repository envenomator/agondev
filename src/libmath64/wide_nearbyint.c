#include "fdlibm.h"

long double nearbyintl(long double x)
{
    return (Wide){.bits=f64_roundToInt((Wide){.f=x}.bits, softfloat_roundingMode, false)}.f;
}

double nearbyint(double) __attribute__((alias("nearbyintl")));

#include "fdlibm.h"

long double ceill(long double x)
{
    return (Wide){.bits=f64_roundToInt((Wide){.f=x}.bits, softfloat_round_max, false)}.f;
}

double ceil(double) __attribute__((alias("ceill")));

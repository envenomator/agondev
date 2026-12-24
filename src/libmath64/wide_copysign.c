#include "fdlibm.h"

long double copysignl(long double x, long double y)
{
    const uint64_t sign = 1ULL<<63;
    return (Wide){.bits=((Wide){.f=x}.bits & ~sign) | ((Wide){.f=y}.bits & sign)}.f;
}

double copysign(double, double) __attribute__((alias("copysignl")));

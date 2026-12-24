#include "fdlibm.h"

long double fmal(long double x, long double y, long double z)
{
    return (Wide){.bits=f64_mulAdd((Wide){.f=x}.bits, (Wide){.f=y}.bits, (Wide){.f=z}.bits)}.f;
}

double fma(double, double, double) __attribute__((alias("fmal")));

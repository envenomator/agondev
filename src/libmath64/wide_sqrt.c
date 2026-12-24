#include "fdlibm.h"

long double sqrtl(long double x)
{
    return (Wide){.bits=f64_sqrt((Wide){.f=x}.bits)}.f;
}

double sqrt(double) __attribute__((alias("sqrtl")));

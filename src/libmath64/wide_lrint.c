#include "fdlibm.h"

long lrintl(long double x)
{
    return (long)rintl(x);
}

long lrint(double) __attribute__((alias("lrintl")));

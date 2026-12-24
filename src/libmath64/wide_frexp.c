#include "fdlibm.h"

long double frexpl(long double x, int * y)
{
    Wide v={.f=x};
    int e=(v.w.hi>>20)&2047;
    *y=0;
    if (e==2047 || !(v.bits<<1)) return x;
    if (!e) {
        v.f *= 0x1p54L;
        e=(v.w.hi>>20)&2047;
        *y=-54;
    }
    *y += e-1022;
    v.w.hi=(v.w.hi&0x800fffffUL)|0x3fe00000UL;
    return v.f;
}

double frexp(double, int *) __attribute__((alias("frexpl")));

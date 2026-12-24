#include "fdlibm.h"

long double nextafterl(long double x, long double y)
{
    if (isnan(x)||isnan(y)) return x+y;
    if (x==y) return y;
    if (x==0) return copysignl(0x1p-1074L,y);
    Wide v={.f=x};
    if ((x<y)==(x>0)) v.bits++;
    else v.bits--;
    return v.f;
}

double nextafter(double, double) __attribute__((alias("nextafterl")));

long double nexttowardl(long double,long double) __attribute__((alias("nextafterl")));
double nexttoward(double,long double) __attribute__((alias("nextafterl")));

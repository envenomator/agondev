#include <math.h>
#include "binary32.h"

float frexpf(float x, int *exponent)
{
    Value v = {.f = x};
    unsigned e = (v.u >> 23) & 255;
    *exponent = 0;
    if (e == 255 || !(v.u & 0x7fffffffUL)) return x;
    if (!e) {
        v.f *= 0x1p24f;
        e = (v.u >> 23) & 255;
        *exponent = -24;
    }
    *exponent += (int)e - 126;
    v.u = (v.u & 0x807fffffUL) | 0x3f000000UL;
    return v.f;
}

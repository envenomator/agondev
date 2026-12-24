#include <math.h>
#include "binary32.h"

float fmodf(float x, float y)
{
    /* IEEE remainder uses the nearest quotient. Correct toward zero
       when the residual has the opposite sign from the dividend. */
    Value r = {.f = remainderf(x, y)};
    if ((r.u & 0x7fffffffUL) >= 0x7f800000UL) return r.f;
    if ((r.u ^ (Value){.f = x}.u) >> 31)
        return r.f + copysignf(y, x);
    return r.f;
}

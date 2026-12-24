#include <math.h>
#include "binary32.h"

float nextafterf(float x, float y)
{
    if (isnan(x) || isnan(y)) return x+y;
    if (x==y) return y;
    if (x==0) return copysignf(0x1p-149f,y);
    Value v={.f=x};
    if ((x<y)==(x>0)) ++v.u;
    else --v.u;
    return v.f;
}

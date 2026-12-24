#include "fdlibm.h"

float exp2f(float x)
{
    return expf(x * AGON_LN2_F);
}

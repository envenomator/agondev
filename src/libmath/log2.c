#include "fdlibm.h"

float log2f(float x)
{
    return logf(x) * (1.0f / AGON_LN2_F);
}

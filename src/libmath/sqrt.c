#include <math.h>
#include "binary32.h"

float sqrtf(float x)
{
    return (Value){.bits = f32_sqrt((Value){.f = x}.bits)}.f;
}

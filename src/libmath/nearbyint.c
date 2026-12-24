#include <math.h>
#include "binary32.h"

float nearbyintf(float x)
{
    Value input = {.f = x};
    Value result = {.bits = f32_roundToInt(input.bits, softfloat_roundingMode, false)};
    return result.f;
}

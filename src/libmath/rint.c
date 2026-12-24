#include <math.h>
#include "binary32.h"

float rintf(float x)
{
    Value input = {.f = x};
    Value result = {.bits = f32_roundToInt(input.bits, softfloat_roundingMode, true)};
    return result.f;
}

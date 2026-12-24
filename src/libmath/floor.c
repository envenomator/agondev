#include <math.h>
#include "binary32.h"

float floorf(float x)
{
    Value input = {.f = x};
    Value result = {.bits = f32_roundToInt(input.bits, softfloat_round_min, false)};
    return result.f;
}

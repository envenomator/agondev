#include "platform.h"
#include "softfloat.h"

int32_t agon_dtol(float64_t x)
{
    return f64_to_i32_r_minMag(x, true);
}

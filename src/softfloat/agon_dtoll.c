#include "platform.h"
#include "softfloat.h"

int64_t agon_dtoll(float64_t x)
{
    return f64_to_i64_r_minMag(x, true);
}

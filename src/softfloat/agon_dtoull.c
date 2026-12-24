#include "platform.h"
#include "softfloat.h"

uint64_t agon_dtoull(float64_t x)
{
    return f64_to_ui64_r_minMag(x, true);
}

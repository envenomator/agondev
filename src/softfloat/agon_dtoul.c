#include "platform.h"
#include "softfloat.h"

uint32_t agon_dtoul(float64_t x)
{
    return f64_to_ui32_r_minMag(x, true);
}

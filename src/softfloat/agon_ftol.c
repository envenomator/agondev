#include "platform.h"
#include "softfloat.h"

uint32_t agon_ftol(uint32_t x)
{
    float32_t a = {x};
    return f32_to_i32_r_minMag(a,true);
}

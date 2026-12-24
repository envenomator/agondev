#include "platform.h"
#include "softfloat.h"

uint32_t agon_ftoul(uint32_t x)
{
    float32_t a = {x};
    return f32_to_ui32_r_minMag(a,true);
}

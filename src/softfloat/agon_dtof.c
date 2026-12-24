#include "platform.h"
#include "softfloat.h"

uint32_t dtof(uint64_t x)
{
    return f64_to_f32((float64_t){x});
}

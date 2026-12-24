#include "platform.h"
#include "softfloat.h"

uint64_t _ftod_c(uint32_t x)
{
    return f32_to_f64((float32_t){x});
}

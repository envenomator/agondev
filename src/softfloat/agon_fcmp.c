#include "platform.h"
#include "softfloat.h"

/* __fcmp compares E:HL (y) against A:BC (x). Combine the former
   f32_eq and f32_lt passes, including their unordered flag behavior. */
int agon_fcmp(uint32_t x, uint32_t y)
{
    uint32_t ax = x & 0x7fffffffUL;
    uint32_t ay = y & 0x7fffffffUL;
    if (ax > 0x7f800000UL || ay > 0x7f800000UL) {
        softfloat_raiseFlags(softfloat_flag_invalid);
        return 1;
    }
    if (x == y || !(ax | ay)) return 0;
    if ((int32_t)(x ^ y) < 0) return (int32_t)y < 0 ? -1 : 1;
    return ((y < x) != ((int32_t)y < 0)) ? -1 : 1;
}

#include "platform.h"
#include "softfloat.h"

int agon_dcmp(uint64_t x, uint64_t y)
{
    uint64_t ax = x & 0x7fffffffffffffffULL;
    uint64_t ay = y & 0x7fffffffffffffffULL;
    if (ax > 0x7ff0000000000000ULL || ay > 0x7ff0000000000000ULL) {
        softfloat_raiseFlags(softfloat_flag_invalid);
        return 1;
    }
    if (x == y || !(ax | ay)) return 0;
    if ((int64_t)(x ^ y) < 0) return (int64_t)x < 0 ? -1 : 1;
    return ((x < y) != ((int64_t)x < 0)) ? -1 : 1;
}

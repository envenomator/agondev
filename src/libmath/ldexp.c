#include <math.h>
#include "binary32.h"

float ldexpf(float x, int n)
{
    /* Keep intermediate products normal when the final result can
       be nonzero. Clamp extreme exponents before constructing 2^n. */
    if (n > 127) {
        x *= 0x1p127f;
        n -= 127;
        if (n > 127) {
            x *= 0x1p127f;
            n -= 127;
            if (n > 127) n = 127;
        }
    } else if (n < -126) {
        x *= 0x1p-102f;
        n += 102;
        if (n < -126) {
            x *= 0x1p-102f;
            n += 102;
            if (n < -126) n = -126;
        }
    }
    return x * (Value){.u = (uint32_t)(n + 127) << 23}.f;
}

#include "platform.h"
#include "internals.h"

/* Products and quotients need only the high bytes of the operands. */
bool agon_productSign64(const uint64_t *a, const uint64_t *b)
{
    const unsigned char *x = (const unsigned char *)a;
    const unsigned char *y = (const unsigned char *)b;
    return (x[7] ^ y[7]) >> 7;
}

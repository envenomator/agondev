#include "platform.h"
#include "internals.h"

int_fast16_t agon_exp64(const uint64_t *bits)
{
    const unsigned char *p = (const unsigned char *)bits;
    uint16_t high = p[6] | ((uint16_t)p[7] << 8);
    return (high >> 4) & 0x7ff;
}

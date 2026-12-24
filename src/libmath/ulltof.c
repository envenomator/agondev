#include "binary32.h"

float ulltof(unsigned long long x)
{
    return (Value){.bits = ui64_to_f32(x)}.f;
}

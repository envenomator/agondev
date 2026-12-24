#include "binary32.h"

float lltof(long long x)
{
    return (Value){.bits = i64_to_f32(x)}.f;
}

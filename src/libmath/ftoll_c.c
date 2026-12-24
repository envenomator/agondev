#include "binary32.h"

long long _ftoll_c(float x)
{
    return f32_to_i64_r_minMag((Value){.f = x}.bits, true);
}

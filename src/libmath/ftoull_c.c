#include "binary32.h"

unsigned long long _ftoull_c(float x)
{
    return f32_to_ui64_r_minMag((Value){.f = x}.bits, true);
}

#include "fdlibm.h"

static uint64_t magnitude(long double x)
{
    return (Wide){.f=x}.bits & 0x7fffffffffffffffULL;
}
bool _isinf64(long double x) { return magnitude(x)==0x7ff0000000000000ULL; }
bool _isnan64(long double x) { return magnitude(x)>0x7ff0000000000000ULL; }
bool _isfinite64(long double x) { return magnitude(x)<0x7ff0000000000000ULL; }
bool _isnormal64(long double x)
{
    uint64_t m=magnitude(x);
    return m>=0x0010000000000000ULL && m<0x7ff0000000000000ULL;
}

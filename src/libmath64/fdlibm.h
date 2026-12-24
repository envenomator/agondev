#ifndef AGON_FDLIBM64_H
#define AGON_FDLIBM64_H
#include <math.h>
#include <stdint.h>
#include "../softfloat/platform.h"
#include "../softfloat/softfloat.h"

_Static_assert(sizeof(double)==8 && sizeof(long double)==8, "wide math ABI");
typedef union {
    long double f;
    uint64_t bits;
    struct { uint32_t lo, hi; } w;
} Wide;
#define GET_HIGH_WORD(h,x) ((h)=(Wide){.f=(x)}.w.hi)
#define GET_LOW_WORD(l,x) ((l)=(Wide){.f=(x)}.w.lo)
#define EXTRACT_WORDS(h,l,x) do { Wide tmp_={.f=(x)}; (h)=tmp_.w.hi; (l)=tmp_.w.lo; } while(0)
#define INSERT_WORDS(x,h,l) do { Wide tmp_; tmp_.w.hi=(h); tmp_.w.lo=(l); (x)=tmp_.f; } while(0)
#define SET_HIGH_WORD(x,h) do { Wide tmp_={.f=(x)}; tmp_.w.hi=(h); (x)=tmp_.f; } while(0)
#define SET_LOW_WORD(x,l) do { Wide tmp_={.f=(x)}; tmp_.w.lo=(l); (x)=tmp_.f; } while(0)

long double __kernel_sin(long double,long double,int);
long double __kernel_cos(long double,long double);
long double __kernel_tan(long double,long double,int);
int __kernel_rem_pio2(long double *,long double *,int,int,int,const int32_t *);
int32_t rem_pio2(long double,long double *);
long double lgamma_r(long double,int *);

static inline long double __math_oflow(int negative)
{
    volatile long double x = 0x1p800L;
    return (negative ? -x : x)*x;
}
static inline long double __math_uflow(int negative)
{
    volatile long double x = 0x1p-800L;
    return (negative ? -x : x)*x;
}
static inline int issignaling_inline(long double x)
{
    uint64_t bits = (Wide){.f=x}.bits;
    return (bits & 0x7ff8000000000000ULL)==0x7ff0000000000000ULL
        && (bits & 0x0007ffffffffffffULL);
}
#endif

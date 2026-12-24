#ifndef AGON_FDLIBM_H
#define AGON_FDLIBM_H
#include <stdint.h>
#include <math.h>

/* Single-precision counterparts of the public double constants. */
#define AGON_LN2_F      0.69314718055994530942f
#define AGON_PI_F       3.14159265358979323846f
#define AGON_LOG_2PI_F  1.83787706640934548f

typedef union { float value; uint32_t word; } FloatWord;
#define GET_FLOAT_WORD(i,x) ((i) = (FloatWord){.value=(x)}.word)
#define SET_FLOAT_WORD(x,i) ((x) = (FloatWord){.word=(i)}.value)
#define FLT_UWORD_IS_FINITE(x) ((x)<0x7f800000L)
#define FLT_UWORD_IS_NAN(x) ((x)>0x7f800000L)
#define FLT_UWORD_IS_INFINITE(x) ((x)==0x7f800000L)
#define FLT_UWORD_MAX 0x7f7fffffL
#define FLT_UWORD_EXP_MAX 0x43000000L
#define FLT_UWORD_LOG_MAX 0x42b17217L
#define FLT_UWORD_LOG_2MAX 0x42b2d4fcL
#define FLT_UWORD_HALF_MAX (FLT_UWORD_MAX-(1L<<23))
#define FLT_LARGEST_EXP 254
#define FLT_UWORD_IS_ZERO(x) ((x)==0)
#define FLT_UWORD_IS_SUBNORMAL(x) ((x)<0x00800000L)
#define FLT_UWORD_MIN 1
#define FLT_UWORD_EXP_MIN 0x43160000L
#define FLT_UWORD_LOG_MIN 0x42cff1b5L
#define FLT_SMALLEST_EXP -22

float __kernel_cosf(float,float);
float __kernel_sinf(float,float,int);
float __kernel_tanf(float,float,int);
int __kernel_rem_pio2f(float *,float *,int,int,const uint8_t *);
int32_t rem_pio2f(float,float *);

static inline float __math_oflowf(int negative)
{
    volatile float x = 0x1p100f;
    return (negative ? -x : x) * x;
}

static inline float __math_uflowf(int negative)
{
    volatile float x = 0x1p-100f;
    return (negative ? -x : x) * x;
}
static inline int issignalingf_inline(float x)
{
    uint32_t bits = (FloatWord){.value=x}.word;
    return (bits & 0x7fc00000UL) == 0x7f800000UL && (bits & 0x003fffffUL);
}
#endif

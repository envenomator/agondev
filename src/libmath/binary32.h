#ifndef AGON_BINARY32_H
#define AGON_BINARY32_H
#include "../softfloat/platform.h"
#include "../softfloat/softfloat.h"

typedef union { float f; float32_t bits; uint32_t u; } Value;
_Static_assert(sizeof(float) == 4 && sizeof(double) == 8, "expected 32-bit float and 64-bit double");
#endif

#define LITTLEENDIAN 1
#define SOFTFLOAT_FAST_INT64
#define INLINE static inline
#define INLINE_LEVEL 0

/* Use the existing eZ80 runtime's leading-zero helpers. */
#define SOFTFLOAT_BUILTIN_CLZ 1
#include "opts-GCC.h"

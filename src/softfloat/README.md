# Berkeley SoftFloat for Agon

Source https://github.com/ucb-bar/berkeley-softfloat-3 at
c7108fe3ed4138751b141840b1cc359af0f1d445, binary32 and binary64 subsets with 8086-SSE
specialization. See COPYING.txt and the copy in release/SoftFloat-LICENSE.txt.
CE-Programming/toolchain at 7643f1a71e0d669f67dda22e8a4c38041812ce8a
was consulted for its eZ80 port. That subset primarily targets binary64.

platform.h selects little endian and integer-based 64-bit intermediates.
softfloat.h maps sticky flags and rounding modes to Agon's fenv byte.
softfloat_state.c omits those two globals. Keep these edits on refresh.
The private float32_t uses uint32_t to avoid hidden result pointers.
The crt/sf_*.src adapters call arithmetic and integer-to-float directly.
Arithmetic takes A:BC then E:HL. Comparisons reverse this order.
The 64-bit conversion helpers use a different register convention.
Each operation has its own archive members to limit linked size.

## eZ80 performance changes

The normalized finite paths of f32_div and f32_mul call divSignificands.src
and mulSignificands.src with two 24-bit arguments. Both leave subnormal
input handling, special cases, rounding and exception flags to SoftFloat.
Division computes the leading bit, 24 fraction bits and a sticky remainder.
Multiplication accumulates nine byte products and jams discarded bits.
The shared CRT logical right shift has fast paths for 7 and 23 bits.
agon_fcmp combines equality and less-than while preserving the original
ordering and invalid flag for unordered inputs.

The leading-zero configuration follows CE-Programming/toolchain commit
7643f1a71e0d669f67dda22e8a4c38041812ce8a, src/softfloat/include/platform.h
and opts-GCC.h. Use clzl for uint32_t because unsigned int is 24-bit.
Keep the scalar ABI, configuration and finite kernels on upstream refresh.

## Binary64

float64_t uses a uint64_t scalar. The wide_*.src adapters take binary
operands from BC:DE:HL and the caller's stack. They pass padded nine-byte
slots to C, save IY and restore comparison flags where required. Float
conversions use E:HL. Do not alias __dtol and related helpers to __ftol.
They are needed for long double even in the default configuration.
The LLVM remainder helper calls fmodl for truncating division. The C
remainderl function calls f64_rem for the IEEE nearest-integer quotient.

/* nn::math's conversion inlines (math_Arithmetic.h): the trig table lookups (SinFIdx, CosFIdx,
 * SinCosFIdx) split a phase into its table index and fraction through them. Called as inlines they
 * schedule differently from plain casts written in place. */
#ifndef NN_MATH_MATHARITHMETIC_H
#define NN_MATH_MATHARITHMETIC_H

#include "common.h"
#include <stddef.h>

namespace nn {
namespace math {

static __inline u16 F32ToU16(f32 x)
{
    return (u16)x;
}

static __inline f32 U16ToF32(u16 x)
{
    return (f32)x;
}

/* nn::math::RoundUp: x rounded up to a multiple of the power of two `base`. The mask is a size_t, so a
 * 64-bit x keeps the full-width add and clears its high word (retail's `adds`/`adc`, `and r1, r1, #0`). */
template <typename T>
static __inline T RoundUp(T x, size_t base)
{
    return static_cast<T>((x + (base - 1)) & ~(base - 1));
}

} // namespace math
} // namespace nn

#endif

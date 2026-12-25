/* NON_MATCHING: 33 lines: the header words and the first vector match retail (one stm for its w and the length
 * header); in the copy loop retail computes the remaining count after the first vector and keeps the w/z/y/x
 * pointers in r4/r5/r1/r2 (here r1/r4/r5/r2). */
#include "common.h"

// Append vertex-shader float uniforms in the GPU's reversed component order.
extern "C" u32 *FUN_001a057c(u32 *commands, u32 firstUniform, const f32 (*vectors)[4], s32 count)
{
    *commands++ = firstUniform | 0x80000000;
    *commands++ = 0xf02c0;
    *commands++ = *(const u32 *)&vectors[0][3];
    *commands++ = (((u32)count * 4 - 1) << 20) | 0xf02c1;
    *commands++ = *(const u32 *)&vectors[0][2];
    *commands++ = *(const u32 *)&vectors[0][1];
    *commands++ = *(const u32 *)&vectors[0][0];
    s32 remaining = count - 1;
    if (remaining > 0) {
        const f32 *w = &vectors[1][3];
        const f32 *z = &vectors[1][2];
        const f32 *y = &vectors[1][1];
        const f32 *x = &vectors[1][0];
        f32 *output = (f32 *)commands;
        for (; remaining > 0; --remaining) {
            output[0] = *w;
            output[1] = *z;
            output[2] = *y;
            output[3] = *x;
            w += 4;
            z += 4;
            y += 4;
            x += 4;
            output += 4;
        }
        commands += count * 4 - 4;
    }
    *commands++ = 0;
    return commands;
}

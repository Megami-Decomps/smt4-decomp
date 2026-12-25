#include "shard/W6_W6Match8_GpuDepth.h"

extern "C" {
extern u32 DAT_004e31a0[256];
extern u32 DAT_004e35a0[256];
}
/* gpuEncodeFloat24 (shard/W6_W6Match8_GpuDepth.h) over IV's exponent table, which is still unnamed here. */
static __forceinline u32 encodeGpuFloat24(f32 value)
{
    u32 bits = *(u32 *)&value;
    if ((bits & 0x7FFFFFFF) == 0) {
        return (bits >> 31) << 23;
    }
    return DAT_004e31a0[(bits >> 23) & 0xFF] | ((bits & 0x7FFFFF) >> 7) | ((bits >> 31) << 23);
}

/* Initializes exponent conversion and normalized-byte float24 lookup tables. */
extern "C" void gpuFloat24TablesInitialize(void)
{
    for (s32 i = 0; i < 256; ++i) {
        DAT_004e31a0[i] = (i - 64) * 65536;
    }
    u32 *table = DAT_004e35a0;
    for (s32 i = 0; i < 256; ++i) {
        *table++ = encodeGpuFloat24(static_cast<f32>(i) * (1.0f / 255.0f));
    }
}

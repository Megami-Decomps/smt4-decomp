/* NON_MATCHING: 7 lines: retail stores the grow call's two stack words with stm after the address and size (0x10003 formed
 * as 3 + 0x10000); the build loads 0x10003 from the pool and stores them with strd first. */
#include "nn/Result.h"
#include "shard/GlobalBlocks.h"

extern "C" {

nn::Result svcControlMemory(u32 *outAddress, u32 address, u32 source, u32 size, u32 operation, u32 permission);

/* Resizes the linear heap to `size` bytes (a multiple of 0x1000, and of 0x100000 when a mapped heap grows);
 * a heap resized to nothing forgets its base address. */
u32 FUN_00146b14(u32 size)
{
    if ((size & 0xFFF) != 0) {
        return 0xE0E01BF2;
    }
    u32 address;
    u32 currentSize = g_nnosHeapState.unk04;
    nn::Result result;
    if (size > currentSize) {
        if (currentSize != 0 && ((currentSize | size) & 0xFFFFF) != 0) {
            return 0xE0E01BF2;
        }
        result = svcControlMemory(&address, (currentSize == 0) ? 0 : g_nnosHeapState.unk00 + currentSize, 0,
                                  size - currentSize, 0x10003, 3);
        if ((s32)(result & 0x80000000) < 0) {
            return result;
        }
        if (g_nnosHeapState.unk04 == 0) {
            g_nnosHeapState.unk00 = address;
        }
        g_nnosHeapState.unk04 = size;
    } else {
        result = svcControlMemory(&address, g_nnosHeapState.unk00 + size, 0, currentSize - size, 1, 0);
        if ((s32)(result & 0x80000000) < 0) {
            return result;
        }
        if (size == 0) {
            g_nnosHeapState.unk00 = 0;
        }
        g_nnosHeapState.unk04 = size;
    }
    return result;
}

} /* extern "C" */

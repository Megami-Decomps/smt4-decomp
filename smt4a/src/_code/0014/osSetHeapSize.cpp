/* NON_MATCHING: retail keeps the two calls' stack words and zero source in registers it shares; the build loads them again. */
#include "nn/Result.h"
#include "shard/GlobalBlocks.h"

extern "C" nn::Result svcControlMemory(u32 *outAddress, u32 address, u32 source, u32 size, u32 operation, u32 permission);

extern "C" {

/* Resizes the heap at 0x08000000 to `size` bytes (a multiple of 0x1000): commits the new pages or frees the last ones. */
u32 osSetHeapSize(u32 size)
{
    if ((size & 0xFFF) != 0) {
        return 0xE0E01BF2;
    }
    u32 address;
    u32 currentSize = g_nnosHeapState.unk08;
    nn::Result result;
    if (size > currentSize) {
        result = svcControlMemory(&address, 0x08000000 + currentSize, 0, size - currentSize, 3, 3);
        if ((s32)(result & 0x80000000) < 0) {
            return result;
        }
        g_nnosHeapState.unk08 = size;
    } else {
        result = svcControlMemory(&address, 0x08000000 + size, 0, currentSize - size, 1, 0);
        if ((s32)(result & 0x80000000) < 0) {
            return result;
        }
        g_nnosHeapState.unk08 = size;
    }
    return result;
}

} /* extern "C" */

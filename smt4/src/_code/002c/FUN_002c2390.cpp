#include "gfx/CommandHolder.h"
#include "AsdSDK/Source/Sys/Mem/AsdMemory.h"

/* Flushes the current frame's vertex buffers and line buffer out of the CPU cache. */
extern "C" u32 FUN_002c2390(CommandHolder *state)
{
    for (s32 index = 0; index < state->entryCount; ++index) {
        if (state->entries[index].active) {
            nn_gxlow_CTR_FlushDataCacheForward(streamAddress(state, index), state->count * state->entries[index].componentCount * sizeof(u32));
        }
    }
    u32 slot = 0;
    if (state->bufferIndex != 0) {
        slot = 1;
    }
    return nn_gxlow_CTR_FlushDataCacheForward(state->lines[slot], state->count * sizeof(u16));
}

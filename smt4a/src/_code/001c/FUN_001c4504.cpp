#include "gfx/CommandHolder.h"

extern "C" u32 FUN_001c4598(u32 address, u32 size);

/* Flushes the current frame's vertex buffers and line buffer out of the CPU cache. */
extern "C" u32 FUN_001c4504(CommandHolder *state)
{
    for (s32 index = 0; index < state->entryCount; ++index) {
        if (state->entries[index].active) {
            FUN_001c4598(streamAddress(state, index), state->count * state->entries[index].componentCount * sizeof(u32));
        }
    }
    u32 slot = 0;
    if (state->bufferIndex != 0) {
        slot = 1;
    }
    return FUN_001c4598(state->lines[slot], state->count * sizeof(u16));
}

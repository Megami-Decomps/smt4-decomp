#include "gfx/CombinationState.h"

extern "C" {

void combinationStateBuildOffsets(CombinationState *state)
{
    state->trackOffsets[0] = 0;
    for (s32 i = 1; i < state->trackCount; i++) {
        state->trackOffsets[i] = state->trackSizes[i - 1] + state->trackOffsets[i - 1];
    }

    state->sizeTable[0] = 0;
    u8 dependent = 1;
    u8 independent = 0;
    for (u32 i = 1; i < state->trackCount + 1; i++) {
        if (!state->tracks[i - 1]->dependent) {
            state->sizeTable[i] = independent;
            independent += state->dependentCount + 1;
        } else {
            state->sizeTable[i] = dependent++;
        }
    }

    u32 combinationCount = (state->trackCount - state->dependentCount) * (state->dependentCount + 1);
    state->combinationOffsets[0] = 0;
    for (u32 i = 1; i < combinationCount; i++) {
        state->combinationOffsets[i] = state->combinationSizes[i - 1] + state->combinationOffsets[i - 1];
    }
}

} /* extern "C" */

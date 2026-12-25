/* NON_MATCHING: retail counts the inner loop down over one load of the track count and saves one more
 * register; the outer loops pick other registers. */
#include "gfx/CombinationState.h"

extern "C" {

/* Carves the tables out of `buffer`: per-track sizes, then one size per combination of an independent
 * track with no or one dependent track, then the offset tables. */
void combinationStateLayOutTables(CombinationState *state, u32 *buffer)
{
    state->values = buffer;
    buffer += state->valueCount;
    state->trackSizes = buffer;
    buffer += state->trackCount;
    state->unkb4 = buffer;
    u32 words = 0;
    for (u8 i = 0; i < state->trackCount; i++) {
        const CombinationTrack *track = state->tracks[i];
        const CombinationEntry *entries = (const CombinationEntry *)((const u8 *)track + track->entryOffset);
        for (u32 entry = 0; entry < track->entryCount; entry++) {
            switch (entries[entry].kind) {
            case 0:
                break;
            case 1:
                words += 2;
                break;
            case 2:
                words += 6;
                break;
            }
        }
        buffer += words;
        state->trackSizes[i] = words;
        words = 0;
    }

    state->dependentCount = 0;
    for (u8 i = 0; i < state->trackCount; i++) {
        state->dependentCount += state->tracks[i]->dependent;
    }

    state->combinationSizes = buffer;
    u32 combinationCount = (state->trackCount - state->dependentCount) * (state->dependentCount + 1);
    u8 combination = 0;
    for (u8 i = 0; i < state->trackCount; i++) {
        if (state->tracks[i]->dependent) {
            continue;
        }
        state->combinationSizes[combination++] = 0x26;
        u8 j = 0;
        do {
            const CombinationTrack *track = state->tracks[j];
            if (track->dependent) {
                state->combinationSizes[combination++] = track->blend == 1 ? 0x32 : 0x30;
            }
        } while (++j < state->trackCount);
    }

    buffer += combinationCount;
    state->combinations = buffer;
    for (u8 i = 0; i < combinationCount; i++) {
        buffer += state->combinationSizes[i];
    }
    state->trackOffsets = buffer;
    buffer += state->trackCount;
    state->sizeTable = buffer;
    buffer += state->trackCount + 1;
    state->combinationOffsets = buffer;
}

} /* extern "C" */

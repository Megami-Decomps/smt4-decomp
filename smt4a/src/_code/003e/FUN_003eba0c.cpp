/* NON_MATCHING: 4 lines: retail zeroes the candidate loop's index first and copies it to the count; the build does the
 * reverse. Declaring `s32 i = 0; u8 count = 0;` before a `for (; ...)` gives IDENTICAL, but no other spelling does. */
#include "common.h"

#define BTL_PICK_SLOTS 5
#define BTL_PICK_CANDIDATES 50

struct BtlPickState {
    /* 0x0000 */ u8 unk0000[0x1ec8];
    /* 0x1ec8 */ u16 picks[BTL_PICK_SLOTS];
};

struct BtlPickCandidates {
    /* 0x00 */ u8 unk00[0xc];
    /* 0x0c */ u32 ids[BTL_PICK_CANDIDATES];
};

extern "C" {

/* Copies the distinct nonzero candidate ids into the five pick slots, repeating the picks to fill the rest. */
void FUN_003eba0c(BtlPickState *state, const BtlPickCandidates *candidates)
{
    u8 count = 0;
    for (s32 i = 0; i < BTL_PICK_CANDIDATES; i++) {
        if (candidates->ids[i] != 0) {
            if (state->picks[0] != candidates->ids[i]) {
                if (state->picks[1] != candidates->ids[i]) {
                    if (state->picks[2] != candidates->ids[i]) {
                        if (state->picks[3] != candidates->ids[i]) {
                            if (state->picks[4] != candidates->ids[i]) {
                                state->picks[count] = candidates->ids[i];
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }
    if (count != 0) {
        u8 source = 0;
        if (count < BTL_PICK_SLOTS) {
            for (s32 slot = count; slot < BTL_PICK_SLOTS; slot++) {
                state->picks[slot] = state->picks[source];
                source++;
                if (source > count) {
                    source = 0;
                }
            }
        }
    }
}

} /* extern "C" */

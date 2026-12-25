/* NON_MATCHING: 4 lines: retail zeroes the candidate loop's index first and copies it to the count; the build does the
 * reverse. Declaring `s32 i = 0; u8 count = 0;` before a `for (; ...)` gives IDENTICAL, but no other spelling does. */
#include "common.h"

/* The source of the ids: fifty candidates. */
struct IdCandidates {
    /* 0x00 */ u8 unk00[0xc];
    /* 0x0c */ u32 ids[50];
};

/* The owner of the five picked ids. */
struct IdPicks {
    /* 0x0000 */ u8 unk0000[0x1e8c];
    /* 0x1e8c */ u16 ids[5];
};

extern "C" {
/* Picks the distinct nonzero candidate ids into the five slots, then fills the remaining slots by
 * repeating the picked ones. */
void FUN_00337f98(IdPicks *picks, IdCandidates *candidates)
{
    u8 count = 0;
    for (s32 i = 0; i < 50; i++) {
        if (candidates->ids[i] != 0) {
            if (picks->ids[0] != candidates->ids[i]) {
                if (picks->ids[1] != candidates->ids[i]) {
                    if (picks->ids[2] != candidates->ids[i]) {
                        if (picks->ids[3] != candidates->ids[i]) {
                            if (picks->ids[4] != candidates->ids[i]) {
                                picks->ids[count] = candidates->ids[i];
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
        if (count < 5) {
            for (s32 slot = count; slot < 5; slot++) {
                picks->ids[slot] = picks->ids[source];
                source++;
                if (source > count) {
                    source = 0;
                }
            }
        }
    }
}
}

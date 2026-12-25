/* The track combinations Apocalypse builds from a combination file (trackCombinationInitialize). */
#ifndef GFX_COMBINATIONSTATE_H
#define GFX_COMBINATIONSTATE_H

#include "common.h"

/* One 0x14-byte entry of a track's table; its kind decides the words it needs. */
struct CombinationEntry {
    /* 0x00 */ u16 kind;
    /* 0x02 */ u8 unk02[0x12];
};

struct CombinationTrack {
    /* 0x00 */ u8 unk00[6];
    /* 0x06 */ u8 dependent;
    /* 0x07 */ u8 unk07[0xD];
    /* 0x14 */ u8 blend;
    /* 0x15 */ u8 unk15[3];
    /* 0x18 */ u32 entryOffset;         /* from the track's start */
    /* 0x1C */ u32 entryCount;
};

struct CombinationState {
    /* 0x00 */ s32 primary;
    /* 0x04 */ s32 secondary;
    /* 0x08 */ u32 combinedSize;
    /* 0x0C */ u8 trackCount;
    /* 0x0D */ u8 unk0d[3];
    /* 0x10 */ CombinationTrack *tracks[32];
    /* 0x90 */ void *data;
    /* 0x94 */ u32 dataSize;
    /* 0x98 */ u32 *values;
    /* 0x9C */ u32 valueCount;
    /* 0xA0 */ u8 mode;
    /* 0xA1 */ u8 unka1[3];
    /* 0xA4 */ u32 unka4;
    /* 0xA8 */ u32 unka8;
    /* 0xAC */ u32 *combinations;
    /* 0xB0 */ u32 *combinationSizes;
    /* 0xB4 */ u32 *unkb4;              /* one word per track */
    /* 0xB8 */ u32 *trackSizes;
    /* 0xBC */ u32 dependentCount;
    /* 0xC0 */ u32 *trackOffsets;
    /* 0xC4 */ u32 *sizeTable;          /* entry zero is the size for selection -1 */
    /* 0xC8 */ u32 *combinationOffsets;
};

extern "C" {
/* Lays the combination tables out in `buffer` and sizes every combination. */
void combinationStateLayOutTables(CombinationState *state, u32 *buffer);
/* Fills the offset tables from the sizes. */
void combinationStateBuildOffsets(CombinationState *state);
}

#endif

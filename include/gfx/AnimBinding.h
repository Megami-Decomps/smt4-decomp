/* Apocalypse model animations: a set of tracks, and the per-material state the UV visibility tracks drive. */
#ifndef GFX_ANIMBINDING_H
#define GFX_ANIMBINDING_H

#include "common.h"

struct AnimTrackInfo {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u16 target;       /* 0x32: the key drives one visibility bit per material */
    /* 0x06 */ s16 kind;
};

/* The time range of a track's keys, with its repeat methods (FUN_001b3780 reads them). */
struct AnimTrackRange {
    /* 0x00 */ f32 start;
    /* 0x04 */ f32 end;
    /* 0x08 */ u8 methods[4];
};

/* On/off keys over a time range, one bit per frame. */
struct AnimBoolCurve {
    /* 0x00 */ AnimTrackRange range;
    /* 0x0C */ const u8 *keys;
    /* 0x10 */ u32 keyCount;
};

struct AnimVisibilityTrack {
    /* 0x00 */ AnimTrackInfo info;
    /* 0x08 */ AnimBoolCurve curve;
};

struct AnimBinding {
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ AnimTrackInfo **tracks;
    /* 0x10 */ u32 trackCount;
};

struct UvAnimStates {
    /* 0x00 */ u8 *visibilityBits;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ u8 visible;
};

/* The material each track drives, 0xFFFF for none. */
struct UvAnimBindings {
    /* 0x00 */ u16 *materials;
};

extern "C" {
/* `time` wrapped into the range by its repeat methods. */
f32 FUN_001b3780(const AnimTrackRange *range, f32 time);
/* Applies the visibility tracks of `anim` at `time`. */
void uvAnimApplyVisibility(AnimBinding *anim, UvAnimStates *states, const UvAnimBindings *bindings, f32 time);
}

#endif

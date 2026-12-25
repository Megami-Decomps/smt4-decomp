#include "common.h"

struct ActiveChild {
    u32 unk00;
    u32 flags; // 0x04
};
struct ActivityParameters {
    u8 unk00[0x34];
    f32 weight; // 0x34
};
struct ActivityOverride {
    u32 unk00;
    u32 flags; // 0x04
    u8 unk08[8];
    ActivityParameters parameters; // 0x10
};
struct ActivityOwner {
    u32 unk00;
    u32 resource; // 0x04
    u32 unk08;
    ActivityParameters *parameters; // 0x0c
    u32 enabled; // 0x10
    u32 unk14;
    ActiveChild **begin; // 0x18
    ActiveChild **end; // 0x1c
    u8 unk20[0x14];
    u32 flags; // 0x34
};
extern "C" ActivityOverride *DAT_0056fcb8;

// The parameters in force: the override's while both its low flag bits are set, else the owner's
// (the same selection as FUN_00146314's activeParameters and FUN_00145f94's activeAnimations).
static __inline ActivityParameters *activeParameters(ActivityOwner *owner)
{
    ActivityOverride *override = DAT_0056fcb8;
    if (override != NULL && (override->flags & 1) && (override->flags & 2)) {
        return &override->parameters;
    }
    return owner->parameters;
}

// Report whether an enabled owner has a weighted parameter set and at least one active child (an empty child
// list is answered before the count).
extern "C" bool FUN_00158124(ActivityOwner *owner)
{
    if (owner->flags & 1)
        return false;
    u32 enabled = owner->enabled;
    u32 resource = owner->resource;
    ActivityParameters *parameters = activeParameters(owner);
    if (!enabled || !resource || !parameters || parameters->weight == 0.0f)
        return false;
    if (owner->begin == owner->end)
        return false;
    s32 activeCount = 0;
    ActiveChild **child = owner->begin;
    do {
        if (!((*child)->flags & 1))
            ++activeCount;
    } while (++child != owner->end);
    return activeCount != 0;
}

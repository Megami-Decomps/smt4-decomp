#include "common.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"

extern "C" {

/* The target object: a center point at 0x18. */
struct CenterTarget {
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ s16 centerX;
    /* 0x1A */ s16 centerY;
};

/* Moves the target's center. */
static void centerTargetSet(CenterTarget *target, s16 x, s16 y)
{
    target->centerX = x;
    target->centerY = y;
}

/* Stores the center of the looked-up rectangle (its size override if present) in the target. */
void uiStoreTextureEntryCenter(CenterTarget *target, u32 file, s32 id)
{
    TextureTableEntryIV *rect = asdTMTexTableEntryAt(file, id);

    if (rect->placement != NULL) {
        centerTargetSet(target, rect->x + rect->placement->width / 2, rect->y + rect->placement->height / 2);
    } else {
        centerTargetSet(target, rect->x + (rect->width & 0x7FFF) / 2, rect->y + (rect->height & 0x7FFF) / 2);
    }
}

} /* extern "C" */

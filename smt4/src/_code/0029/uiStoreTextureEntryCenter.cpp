#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTableEntry.h"
#include "ui/UiTexturePlacement.h"

/* Moves the target's center. */
static void centerTargetSet(PointDeltaWork *target, s16 x, s16 y)
{
    target->x = x;
    target->y = y;
}

// Store the layout rectangle's center, using the placement's size when present.
extern "C" void uiStoreTextureEntryCenter(PointDeltaWork *target, u32 table, s32 image)
{
    const TextureTableEntryIV *entry = asdTMTexTableEntryAt(table, image);
    if (entry->placement != NULL) {
        centerTargetSet(target, entry->x + entry->placement->width / 2, entry->y + entry->placement->height / 2);
    } else {
        centerTargetSet(target, entry->x + (entry->width & 0x7FFF) / 2, entry->y + (entry->height & 0x7FFF) / 2);
    }
}

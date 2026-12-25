#include "shop/ShopItemDescription.h"

extern "C" {
s32 tableGroupFindEntryIndex(u32, const char *);
s32 scrScriptProcessStartEntry(u32, s32);
u32 scrRunOpcodesStub(u32);
extern const char DAT_005332dc[];

// Run the shop description preamble followed by up to three item-specific scripts.
void npcShopRunItemDescriptionScripts(ShopItemDescription *description)
{
    s32 entry;

    switch (description->selectionState.state) {
    case 0:
        description->progress.nextEntry = 0;
        description->selectionState.state = 1;
        // Fall through to start the preamble immediately.
    case 1: {
        entry = tableGroupFindEntryIndex(description->tableGroup, DAT_005332dc);
        if (entry >= 0)
            scrScriptProcessStartEntry(description->script, entry);
        description->selectionState.state = 3;
        break;
    }
    case 2:
        for (s32 i = description->progress.nextEntry; i < 3; ++i) {
            if (description->entries[i].scriptEntry != 0) {
                u16 scriptEntry = description->entries[i].scriptEntry;
                scrScriptProcessStartEntry(description->script, scriptEntry);
                ++description->progress.nextEntry;
                description->selectionState.state = 3;
                return;
            }
        }
        description->selectionState.state = 99;
        break;
    case 3:
        if (scrRunOpcodesStub(description->script) != 2)
            break;
        if (description->progress.nextEntry < 3) {
            description->selectionState.state = 2;
            break;
        }
        description->selectionState.state = 99;
        break;
    case 99:
        npcShopChangeDescriptionMode(description, 3);
        break;
}
}
}

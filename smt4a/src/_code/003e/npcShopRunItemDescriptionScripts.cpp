/* NON_MATCHING: 62 lines: the switch and the shared `state = 99` tail now follow retail; retail keeps the zero in r0 and
 * the state in r1 (the build swaps them), so the mode-99 reset stores mode alone and then stm {state, previousMode},
 * and it schedules the found entry's state store (with writeback) after reloading nextEntry. The mode switch goes
 * through npcShopChangeDescriptionMode as in npcShopUpdateItemDescription (fewer lines open-coded). */
#include "shop/ShopItemDescription.h"

extern "C" {
s32 tableGroupFindEntryIndex(u32, const char *);
s32 scrScriptProcessStartEntry(u32, s32);
u32 scrRunOpcodesStub(u32);
extern const char DAT_005332dc[];

// Run the shop description preamble followed by up to three item-specific scripts.
void npcShopRunItemDescriptionScripts(ShopItemDescription *description)
{
    switch (description->selectionState.state) {
    case 0:
        description->progress.nextEntry = 0;
        description->selectionState.state = 1;
        // Fall through to start the preamble immediately.
    case 1: {
        s32 entry = tableGroupFindEntryIndex(description->tableGroup, DAT_005332dc);
        if (entry >= 0)
            scrScriptProcessStartEntry(description->script, entry);
        description->selectionState.state = 3;
        break;
    }
    case 2:
        for (s32 i = description->progress.nextEntry; i < 3; ++i) {
            if (description->entries[i].scriptEntry != 0) {
                scrScriptProcessStartEntry(description->script, description->entries[i].scriptEntry);
                description->selectionState.state = 3;
                ++description->progress.nextEntry;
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

/* NON_MATCHING: 57 lines (written as the IDENTICAL IV twin): in the full list's first row retail keeps the cursor position
 * in r5 across the panel-state test (the build in r0), and the stock grid's pointer and page offset trade r5/r6. */
#include "ui/PartyPanelStateA.h"
#include "ui/PartyGridIndex.h"
#include "code/Code002a.h"
#include "code/Code002a_VariantA.h"

struct PartySelectionSlotTable { u8 unk0000[0x1c9f]; s8 indices[1]; };
struct PartySelectionDemon { u8 unk00[0x62]; s16 id; };
extern "C" {
const PartySelectionSlotTable *gameGetSlotTable();
const PartySelectionDemon *gameGetSlotRecord(s32);
const PartySelectionDemon *btlMainGetUnk14();
}

static __inline s32 selectedPartyPositionToSlot(s32 position)
{
    if (position == 0) {
        return -1;
    }
    return gameGetSlotTable()->indices[position];
}

/* Resolves the active party-panel selection to the persistent unit's id, or -1 when no unit is selected. */
extern "C" s32 partyPanelGetSelectedDemonId()
{
    PartyPanelStateA *panel = g_partyPanel;
    s32 slot = 0;
    bool stockSelected = false;
    s32 stockIndex = 0;
    if (panel->pendingState == 6 || panel->sceneState == 6) {
        if (panel->alternate != 0) {
            stockIndex = partyGridGetCursorIndex(&panel->stockGridAlternate);
        } else {
            stockIndex = listCursorGetRowIfUnblocked(&panel->stockGrid) * 4 + panel->page * 12;
            stockIndex += listCursorGetRowOfChildIfUnblocked(&panel->stockGrid);
        }
        stockSelected = true;
    } else if (panel->pendingState == 4 || panel->sceneState == 4) {
        slot = selectedPartyPositionToSlot(listCursorGetRowOfChildIfUnblocked(&panel->partyGrid));
    } else if (panel->pendingState == 8 || panel->sceneState == 8) {
        GridNavigation *part = &panel->fullGrid;
        if (panel->alternate != 0) {
            part = &panel->fullGridAlternate;
        }
        if (listCursorGetRowIfUnblocked(part) < 1) {
            s32 position = listCursorGetRowOfChildIfUnblocked(part);
            if (g_partyPanel != NULL && g_partyPanel->panelState == 20) {
                slot = partyWidgetGetUnitId(panel->characters[position]);
            } else {
                slot = selectedPartyPositionToSlot(position);
            }
        } else {
            if (panel->alternate != 0) {
                stockIndex = partyGridGetCursorIndex(part);
            } else {
                stockIndex = listCursorGetRowIfUnblocked(part) * 4 + panel->page * 12;
                stockIndex += listCursorGetRowOfChildIfUnblocked(part);
            }
            stockIndex -= 4;
            stockSelected = true;
        }
    } else if (panel->pendingState == 10 || panel->sceneState == 10) {
        slot = panel->selection;
    }
    if (stockSelected) {
        slot = (s32)panel->entries[stockIndex].packedIndex;
    }
    if (slot != -2) {
        if (slot >= 0) {
            return gameGetSlotRecord(slot)->id;
        }
    } else {
        const PartySelectionDemon *unit = btlMainGetUnk14();
        if (unit != NULL) {
            return unit->id;
        }
    }
    return -1;
}

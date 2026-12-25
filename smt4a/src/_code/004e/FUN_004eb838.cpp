/* NON_MATCHING: 24 lines. The kind tests, both globals and the found branch's store match retail; retail
 * hoists the slot-size constant and the slot pointer load above the kind-13 test, armcc loads them in each
 * branch. */
#include "battle/btlUnit.h"
#include "battle/btlEvent.h"
#include "battle/btlAction.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"


extern "C" {
extern BtlEvent *g_btlEvent;
bool isEntryUsable(BtlEvent *event);
void *FUN_004d7a70(BtlEvent *event, s32 kind, s32 selectionIndex, u32 flags);

/* Requests the slot's follow-up command: 0x1a when the event still holds a matching entry, else 9 for
 * action kind 13 and 11 for the others. */
void FUN_004eb838(BtlMainStateA **owner, BtlUnitA *unit)
{
    if (!isEntryUsable(g_btlEvent)) {
        bool found;
        if (unit->data->actionKind == 11)
            found = FUN_004d7a70(g_btlEvent, 7, unit->entry->selectionIndex, 0) != NULL;
        else
            found = FUN_004d7a70(g_btlEvent, 3, unit->entry->selectionIndex, 0) != NULL;
        if (found) {
            g_btlAction.slots[(*owner)->unitRecord.currentSlot].setCommand(0x1a);
            return;
        }
    }
    if (unit->data->actionKind != 13)
        g_btlAction.slots[(*owner)->unitRecord.currentSlot].setCommand(11);
    else
        g_btlAction.slots[(*owner)->unitRecord.currentSlot].setCommand(9);
}
}

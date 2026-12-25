#include "battle/PartySelection.h"
#include "gamedata/SaveSlotTableIV.h"

/* unit-local: the part of the command menu work the party selection uses. */
struct SelectionView {
    u8 prefix[0x3064];
    s32 selection;
    u8 unk3068[0x3f4];
    u8 selected[4];
};
typedef char SelectionViewOffsets[offsetof(SelectionView, selection) == 0x3064 && offsetof(SelectionView, selected) == 0x345c ? 1 : -1];

extern "C" {
void btlCommandMenuResolveLayout(void *work, u16 *kind, s16 *index);

/* Expands the selected party entry or the checked entries to a target mask. */
u32 partySelectionExpandMask(SelectionView *work, u64 *targets, s64 *commandIndex)
{
    if (work->selection < 0)
        return 0;
    *targets = 0;
    *commandIndex = 0;
    const SaveSlotTableIV *slots = gameGetSlotTable();
    if (work->selection == PARTY_SELECT_CHECKED) {
        if (work->selected[0])
            ++*targets;
        for (u32 slot = 0; slot < 3; ++slot) {
            if (work->selected[slot + 1]) {
                *targets += partySelectionBit(slots->active[slot]);
            }
        }
    } else if (work->selection >= 0) {
        if (work->selection == 0)
            *targets = 1;
        else
            *targets = partySelectionBit(slots->active[work->selection - 1]);
    }
    u16 kind = 0;
    s16 index = 0;
    btlCommandMenuResolveLayout(work, &kind, &index);
    *commandIndex = index;
    return 1;
}
}

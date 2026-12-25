#include "gamedata/GameSaveDataA.h"
#include "gamedata/SaveSlotTable.h"

/* The stock slot at `index`, or NULL past the twelfth (saveSlotFindSelected's getSlot). */
static __inline PartySlotA *partySlotAt(u16 index)
{
    if (index >= 12) {
        return NULL;
    }
    return &gameGetSlotTable()->slots[index];
}

/* saveSlotFindSelected's body, inlined here. */
static __inline PartySlotA *findPreferredPartySlot(void)
{
    SaveSlotTableA *party = gameGetSlotTable();
    if (party->preferredId == 0)
        return NULL;
    for (s32 i = 0; i < 12; ++i) {
        PartySlotA *slot = partySlotAt(i);
        if (slot->id == party->preferredId)
            return slot;
    }
    return NULL;
}

/* Present the preferred party slot first, leaving every other slot in table order. */
extern "C" PartySlotA *partyGetSlotPreferredFirst(u32 index)
{
    PartySlotA *preferred = findPreferredPartySlot();
    PartySlotA *result = NULL;
    if (index < 12) {
        if (!preferred) {
            result = &gameGetSlotTable()->slots[index];
        } else {
            PartySlotA *ordered[12] = {NULL};
            ordered[0] = preferred;
            s32 count = 1;
            for (s32 i = 0; i < 12; ++i) {
                PartySlotA *slot = partySlotAt(i);
                if (slot != preferred)
                    ordered[count++] = slot;
            }
            result = ordered[index];
        }
    }
    return result;
}

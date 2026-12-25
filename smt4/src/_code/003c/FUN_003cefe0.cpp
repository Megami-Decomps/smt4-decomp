/* NON_MATCHING: candidate flags collapse to an OR test, loop branches and status-query scratch allocation differ. */
#include "battle/BtlEntry.h"
#include "util/Random.h"
#include "battle/btlMain.h"
#include "battle/btlAction.h"
#include "battle/BtlGlobals.h"

extern "C" {
void *asdOperatorNewC(u32);
void asdMemFreeIfNotNull(void *);
u32 btlSkillHitFlags(s32, u32, s32, s32); // declcheck: local (kept as drafted until this unit is rewritten)
u32 btlGetPassiveAffinityOverride(u32, u32); // declcheck: local (kept as drafted until this unit is rewritten)
void FUN_00246e24(u32, u32, BtlActionRecord *, u32, s32);
void btlSubmitAction(u32, BtlEntry *, s32);

void FUN_003cefe0(BtlMainState **owner, u32 action, u32 parameter)
{
    if ((*owner)->battleFlags & 4)
        return;
    bool noCandidates = true;
    bool noIncapacitated = true;
    s32 *candidates = static_cast<s32 *>(asdOperatorNewC(4 * sizeof(s32)));
    s8 count = 0;
    for (s32 i = 0; i < 4; ++i) {
        BtlEntry *entry = &(*owner)->entries[i];
        if ((entry->flags & BTL_ENTRY_FLAG_ACTIVE) && !(entry->flags & BTL_ENTRY_FLAG_BLOCKED) &&
            !(entry->data.statusFlags & 0x400) && !(entry->data.statusFlags & 4)) {
            if (!(entry->data.statusFlags & 0x200)) {
                u32 status = btlSkillHitFlags(entry->ids[0], 15, 2, -1);
                u32 passive = btlGetPassiveAffinityOverride(entry->ids[0], 15);
                if (!((status | passive) & 0x170000)) {
                    noCandidates = false;
                    candidates[count++] = entry->ids[0];
                }
            } else {
                noIncapacitated = false;
            }
        }
    }
    if (!noCandidates && !noIncapacitated && count &&
        (randRange(99) < 15 || ((*owner)->editorControl.flags & 0x1000000))) {
        BtlActionRecord *record = &(*owner)->actions[candidates[randRange(static_cast<u16>(count - 1))]];
        FUN_00246e24(parameter, action, record, 0x200, 1);
        BtlEntry *entry = btlMainFindEntryByListedId(*owner, record->memberId);
        entry->data.primaryFlags = 0;
        entry->data.alternateFlags |= 0x10;
        btlSubmitAction(0x1C, entry, 1);
    }
    asdMemFreeIfNotNull(candidates);
}
}

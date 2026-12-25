/* NON_MATCHING: 27 lines (20 with the command's words passed as scalars, before btlAppendPendingCommand's by-value command
 * was recovered). Retail keeps the queue kind 4 in fp across the loop and reads the action status with add + ldr #80; the build keeps 80 in fp for a register-offset load. */
#include "battle/BtlEntry.h"
#include "battle/BtlUnitTarget.h"
#include "battle/btlMain.h"
#include "battle/BtlPendingCommands.h"
#include "battle/btlAction.h"
#include "battle/BtlGlobals.h"

extern "C" {
s32 valueRangeSameSide(s32, s32); // declcheck: local (the shared declaration does not compile here or changes this unit)
u16 btlEntryRollPassiveSkill(u32);

/* Queue triggered passive responses from eligible allies of the listed subject. */
u32 btlQueueAllyFollowUps(BtlMainState **state, void *copies, s32 subject, s32 target)
{
    if (btlUnitTargetIsDefeated(state, (BtlUnit *)copies, target) != 0) {
        return 0;
    }
    BtlEntry *entry = btlMainFindEntryByListedId(*state, subject);
    if ((entry->flags & 2) != 0 && questCurrentIsFlagged()) {
        return 0;
    }
    u32 queued = 0;
    for (s32 i = 0; i < BTL_ENTRY_COUNT; ++i) {
        if (((*state)->actions[i].status & 1) != 0 && ((*state)->actions[i].status & 0x80) != 0 &&
            i != subject &&
            valueRangeSameSide(i, subject)) {
            BtlEntry *candidate = btlMainFindEntryByListedId(*state, i);
            if ((candidate->data.statusFlags & 0x1C0) == 0) {
                u16 skill = btlEntryRollPassiveSkill(i);
                if (skill != 0) {
                    BtlPendingCommand command;
                    command.kind = 4;
                    command.unitIndex = (*state)->actions[i].participant.combatantIndex;
                    command.first = (*state)->actions[target].participant.combatantIndex;
                    command.second = skill;
                    btlAppendPendingCommand(*state, command);
                    queued = 1;
                }
            }
        }
    }
    return queued;
}
}

/* NON_MATCHING: two instructions differ in order: retail forms the combatant's data address before it clears the
 * history index, the build after. */
#include "battle/BtlEntry.h"
#include "battle/btlMain.h"
#include "battle/BattleActionHistory.h"
#include "battle/btlAction.h"

/* The combatant whose member list holds `memberId`, or NULL. */
static __inline BtlEntry *findActionCombatant(BtlMainState *state, s16 memberId)
{
    BtlEntry *found = NULL;
    for (s32 index = 0; index < 109; ++index) {
        for (s32 member = 0; member < 50; ++member) {
            if (state->entries[index].ids[member] < 0)
                break;
            if (state->entries[index].ids[member] == memberId) {
                found = &state->entries[index];
                return found;
            }
        }
    }
    return found;
}

// Restore matching active action values from the previous combatant history.
extern "C" void FUN_0033a01c(BtlMainState* state)
{
    s32 index;
    s32 entry;

    if (state->history != NULL) {
        for (index = 4; index < 54; ++index) {
            BtlActionRecord* action = &state->actions[index];
            if ((action->status & 1) && (action->status & 0x80)) {
                BtlEntry* combatant = findActionCombatant(state, action->memberId);
                const BtlUnitData *data = &combatant->data;
                for (entry = 0; entry < 50; ++entry) {
                    BattleActionHistoryEntry* history = &state->history[entry];
                    if (history->combatant == combatant->selectionIndex && history->member == action->memberId &&
                        history->group == data->id && history->identity == data->parts[0]) {
                        action->restoredValue = history->value;
                        action->history.value = history->value;
                        break;
                    }
                }
            }
        }
    }
}

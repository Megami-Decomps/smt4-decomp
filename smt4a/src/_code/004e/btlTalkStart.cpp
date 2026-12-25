#include "battle/BtlTalkModule.h"
#include "battle/btlAction.h"
#include "battle/btlUnit.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"
#include "ui/UiControl.h"
#include "battle/BtlGlobals.h"

extern "C" {

enum { LISTED_COUNT = 109 };

void dialogClose(s32 mode);
void btlHelpFreeEntries(void);

/* Opens the talk of `unit` with the enemy it chose, or, in a scene with a demon of the stock, with the first enemy. */
void btlTalkStart(BtlMainStateA **reference, BtlUnitA *unit)
{
    BtlMainStateA *battle = *reference;
    s32 enemyId = -1;
    s32 index = 0; /* shared by both searches */

    if ((battle->stateFlags64.bits & g_btlAction.ownDemon) != 0) {
        for (; index < LISTED_COUNT; ++index) {
            BtlCombatantEntryA *entry = &battle->entries[index];
            if ((entry->flags & g_btlAction.entryActive) != 0 &&
                (entry->flags & g_btlAction.entryBlocked) == 0 &&
                entry->ids[0] >= 0 &&
                (entry->flags & g_btlAction.entryEnemy) != 0) {
                enemyId = entry->ids[0];
                break;
            }
        }
    } else {
        for (; index < LISTED_COUNT; ++index) {
            s32 combatant = battle->roster[index].combatant.combatantIndex;
            if (combatant >= 0 && unit->targets[combatant] != 0) {
                enemyId = battle->roster[index].combatant.parameterIndex;
                break;
            }
        }
    }
    if (dialogIsActive() != 0) {
        dialogClose(1);
    }
    btlHelpFreeEntries();
    btlTalkCreate(*reference, unit, 0, enemyId);
}

} /* extern "C" */

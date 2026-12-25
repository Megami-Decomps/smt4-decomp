#include "battle/btlMain.h"
#include "battle/btlAction.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "util/Random.h"
#include "battle/BtlGlobals.h"

namespace {
struct BattleTargetSelectionView {
    BtlMainStateA *battle;
};
}

extern "C" {
void btlActionMarkRandomTargetableUnit(BattleTargetSelectionView *context);
void btlAiMarkHighestHpTarget(BattleTargetSelectionView *context, s32 mode);
void btlMarkUnitByHpRank(BattleTargetSelectionView *context, s32 count);

/* Probabilistically filter eligible combatants, then choose a one-, two- or three-target action. */
void btlActionRollRandomTargets(BattleTargetSelectionView *context)
{
    s32 roll = (s32)lcgRandomRange(99);
    s32 remaining = 0;

    for (s32 index = 0; index < 109; ++index) {
        if ((g_btlAction.entryTargetable & context->battle->entries[index].flags) != 0) {
            s32 chance = btlFindEntryNonzeroRecordValue(context->battle->entries[index].ids[0]);
            if (chance > 0 && (s32)lcgRandomRange(99) > chance) {
                context->battle->entries[index].flags &= ~g_btlAction.entryTargetable;
            } else {
                remaining++;
            }
        }
    }
    if (remaining >= 3) {
        if (roll < 30) {
            btlMarkUnitByHpRank(context, 3);
            return;
        }
        if (roll < 65) {
            btlMarkUnitByHpRank(context, 2);
            return;
        }
    } else {
        if (remaining != 2) {
            btlActionMarkRandomTargetableUnit(context);
            return;
        }
        if (roll < 40) {
            btlMarkUnitByHpRank(context, 2);
            return;
        }
    }
    btlAiMarkHighestHpTarget(context, 0);
}
} /* extern "C" */

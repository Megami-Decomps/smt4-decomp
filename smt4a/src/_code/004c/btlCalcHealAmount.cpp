/* NON_MATCHING: retail's identity FP products/addition are omitted and response-mask loads differ. */
#include "battle/BtlDamage.h"
#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "battle/BattleSkillResponseMasks.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"
#include "gamedata/SaveSlotRecord.h"
#include "gamedata/GameDataAccess_Shard004B.h"

extern "C" {
f32 battleGetPassiveAffinityMultiplier(s32 unit, s32 kind);

s32 btlCalcHealAmount(u32 skill, s32 sourceId, s32 targetId, s32 percentage, f32 amount)
{
    BtlCombatantEntryA *source = btlMainFindEntryByListedId(btlGetMainState(), sourceId);
    BtlCombatantEntryA *target = btlMainFindEntryByListedId(btlGetMainState(), targetId);
    if (percentage > 0) {
        s32 bonus;
        if (target) {
            if (source && !(g_btlSkillResponseMasks.demonKind & source->flags) &&
                (g_btlSkillResponseMasks.demonKind & target->flags)) {
                bonus = target->data.maxHp * percentage / 200;
            } else {
                bonus = target->data.maxHp * percentage / 100;
            }
        } else {
            bonus = recordGetScaledMaximum(gameGetSlotRecord(targetId - 109)) * percentage / 100;
        }
        if (bonus <= 0) {
            bonus = 1;
        }
        amount += (f32)bonus;
    }
    s32 bonusPercentage = btlGetSkillHealBonus(sourceId, skill);
    f32 multiplier = battleGetPassiveAffinityMultiplier(sourceId, 25);
    amount *= multiplier;
    if (bonusPercentage > 0) {
        amount = (1.0f + (f32)bonusPercentage * 0.01f) * amount;
    }
    if (source && target && !(g_btlSkillResponseMasks.demonKind & source->flags) &&
        (g_btlSkillResponseMasks.demonKind & target->flags) && (s32)amount > 9999) {
        amount = 9999.0f;
    }
    return (s32)amount;
}
}

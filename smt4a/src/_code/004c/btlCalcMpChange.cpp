/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlDamageAmount.h"

extern "C" {

/* The most MP of `targetId`, a battle entry or a unit in reserve. */
static __inline s32 targetMaxMp(BtlMainStateA *battle, s32 targetId)
{
    if (targetId < BTL_ENTRY_COUNT)
        return btlFindEntryBlockByMemberId(battle, targetId)->maxMp;
    return gameGetSlotRecord(targetId - BTL_ENTRY_COUNT)->maxMp;
}

/* The MP a skill of `attackerId` takes from `targetId` (`wantDamage`) or an item restores to it; -1 when that does not
 * apply. A target id of BTL_ENTRY_COUNT and up is a unit in reserve. */
s32 btlCalcMpChange(s32 wantDamage, s32 skillId, u32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId)
{
    BtlMainStateA *battle = btlGetMainState();
    const SkillDataRecordA *skill = skillDataFindById(skillId);
    const ConsumableRecordA *item = itemTableGetItemRecord(itemId);
    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlCombatantEntryA *target = btlMainFindEntryByListedId(battle, targetId);
    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, battle, attacker);

    s32 damage = -1;
    s32 recovery = -1;
    bool varies = true;     /* the damage gets a random bonus */
    if (!summary.base.mpDrainPercent && summary.base.hpDrainPercent)
        return -1;          /* it drains HP only */

    if (skill != NULL) {
        if (skill->flags & SKILL_FLAG_NO_AMOUNT)
            return -1;
        f32 power = skillPower(skill, attackerId, targetId);
        if (skill->sort.category == 1) {    /* magic; physical skills take no MP */
            if (skill->flags & SKILL_FLAG_HALVES_MP) {
                damage = target->data.mp / 2;
                varies = false;
            } else if (summary.base.mpDrainPercent) {
                damage = btlCalcMagicDamage(skillId, attackerId, targetId, summary.base.maximumHits, power, rate,
                                            summary.base.minimumHits);
                if (!(attacker->flags & g_btlSkillResponseMasks.demonKind)) {   /* an enemy drains it all */
                    damage /= 3;
                    s32 limit = smirkApplies(summary, attacker) ? 170 : 85;
                    if (damage > limit)
                        damage = limit;
                }
                damage = applyStatusToDamage(damage, attacker, target);
            }
        }
        if (varies)
            damage = varyDamage(damage, battle);
        if (!wantDamage)
            return recovery;
        if (summary.base.mpDrainPercent && damage > target->data.mp)
            damage = target->data.mp;
        return damage;
    }
    if (item == NULL)
        return -1;
    if (item->mpAmount != 0)
        recovery = item->mpAmount;
    if (item->mpPercent != 0)
        recovery = (s32)((f32)(targetMaxMp(battle, targetId) * item->mpPercent) * 0.01f);
    if (wantDamage)
        return damage;
    if (healsOnlyOne(target, targetId) && recovery > 1)
        recovery = 1;
    if (item->flags & 4)            /* restores everything */
        recovery = targetMaxMp(battle, targetId);
    return recovery;
}

} /* extern "C" */

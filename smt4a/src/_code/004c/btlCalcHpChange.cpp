/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlDamageAmount.h"
#include "gamedata/EquipmentRecordA.h"
#include "gamedata/GameDataAccess_Shard004B.h"

extern "C" {

/* The most HP of `targetId`, a battle entry or a unit in reserve. */
static __inline s32 targetMaxHp(BtlMainStateA *battle, s32 targetId)
{
    if (targetId < BTL_ENTRY_COUNT)
        return btlFindEntryBlockByMemberId(battle, targetId)->maxHp;
    return recordGetScaledMaximum(gameGetSlotRecord(targetId - BTL_ENTRY_COUNT));
}

/* The HP a skill, an item or (with neither) a normal attack of `attackerId` takes from `targetId` (`wantDamage`) or
 * restores to it; -1 when that does not apply. A target id of BTL_ENTRY_COUNT and up is a unit in reserve. */
s32 btlCalcHpChange(s32 wantDamage, s32 skillId, s32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId,
                    s32 unused, s32 useKind)
{
    BtlMainStateA *battle = btlGetMainState();
    const SkillDataRecordA *skill = skillDataFindById(skillId);
    const ConsumableRecordA *item = itemTableGetItemRecord(itemId);
    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlCombatantEntryA *target = btlMainFindEntryByListedId(battle, targetId);
    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, battle, attacker);

    s32 damage = -1;
    s32 healing = -1;
    bool varies = true;     /* the damage gets a random bonus */
    if (!summary.base.hpDrainPercent && summary.base.mpDrainPercent)
        return -1;          /* it drains MP only */

    if (skill != NULL) {
        if ((skill->flags & SKILL_FLAG_HALVES_MP) || (skill->flags & SKILL_FLAG_NO_AMOUNT))
            return -1;
        f32 power = skillPower(skill, attackerId, targetId);
        switch (skill->sort.category) {
        case 0:             /* physical */
            if (skill->hpEffect.fixedDamage != 0) {
                damage = skill->hpEffect.fixedDamage;
                varies = false;
            } else {
                damage = btlCalcPhysicalDamage(skillId, 0, attackerId, targetId, power, rate, 0,
                                               summary.base.maximumHits, summary.base.minimumHits);
                damage = applyStatusToDamage(damage, attacker, target);
            }
            break;
        case 1:             /* magic */
            if (skill->flags & SKILL_FLAG_LEAVES_ONE_HP) {
                damage = target->data.hp - 1;
                varies = false;
            } else if (skill->hpEffect.halvesHp) {
                damage = target->data.hp / 2 + (target->data.hp % 2 > 0);
                varies = false;
            } else if (skill->hpEffect.hpPercent) {
                damage = target->data.hp * skill->hpEffect.hpPercent / 100;
                varies = false;
            } else if (skill->hpEffect.fixedDamage != 0) {
                damage = skill->hpEffect.fixedDamage;
                varies = false;
            } else {
                damage = btlCalcMagicDamage(skillId, attackerId, targetId, summary.base.maximumHits, power, rate,
                                            summary.base.minimumHits);
                /* IV cuts an HP draining skill's damage here; Apocalypse still looks the smirk up, but changes nothing. */
                if (summary.base.hpDrainPercent && !(attacker->flags & g_btlSkillResponseMasks.demonKind))
                    smirkApplies(summary, attacker);
                damage = applyStatusToDamage(damage, attacker, target);
            }
            break;
        case 3: {           /* healing */
            u32 amount = skill->usability.healing & 0xFFF;
            if (amount == 4000) {
                healing = target != NULL ? target->data.maxHp
                                         : recordGetScaledMaximum(gameGetSlotRecord(targetId - BTL_ENTRY_COUNT));
            } else if (skill->hpEffect.healPercent != 0 && amount == 0) {
                s32 maxHp = target != NULL ? target->data.maxHp
                                           : recordGetScaledMaximum(gameGetSlotRecord(targetId - BTL_ENTRY_COUNT));
                healing = maxHp * skill->hpEffect.healPercent / 100;
            } else {
                healing = btlCalcHealAmount(skillId, attackerId, targetId, skill->hpEffect.healPercent, (f32)amount);
            }
            if (target != NULL ? (target->data.statusFlags & BTL_STATUS_HEALS_ONE) != 0
                               : bitsAt60Test(gameGetSlotRecord(targetId - BTL_ENTRY_COUNT), 3) != 0) {
                if (healing > 1)
                    healing = 1;
            }
            if (healing < 0)
                healing = 1;
            break;
        }
        case 8:
            if (skill->hpEffect.defeats) {
                if (target->data.hp == 1)
                    damage = 0;
                else
                    damage = useKind == 5 ? target->data.hp - 1 : 1;
                varies = false;
            }
            break;
        }
    } else if (item != NULL) {
        if (item->hpAmount != 0)
            healing = item->hpAmount;
        if (item->hpPercent != 0)
            healing = (s32)((f32)(targetMaxHp(battle, targetId) * item->hpPercent) * 0.01f);
        if (healsOnlyOne(target, targetId) && healing > 1)
            healing = 1;
        if (item->flags & 4)        /* restores everything */
            healing = targetMaxHp(battle, targetId);
    } else {
        s32 weapon;         /* 1: sword or claw, 2: gun */
        if (attacker->flags & g_btlSkillResponseMasks.mappedKind)
            weapon = itemTableGetEquipmentRecord(equipmentId)->slot == 2 ? 1 : 2;
        else
            weapon = summary.base.element == 1 ? 2 : 1;
        damage = btlCalcPhysicalDamage(0, weapon, attackerId, targetId, 1.0f, rate, (s16)summary.base.power,
                                       summary.base.maximumHits, summary.base.minimumHits);
        damage = applyStatusToDamage(damage, attacker, target);
    }

    if (varies)
        damage = varyDamage(damage, battle);
    if (!wantDamage)
        return healing;
    if (summary.base.hpDrainPercent && damage > target->data.maxHp)
        damage = target->data.maxHp;
    return damage;
}

} /* extern "C" */

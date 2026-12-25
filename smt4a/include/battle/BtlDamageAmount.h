#ifndef BATTLE_BTLDAMAGEAMOUNT_H
#define BATTLE_BTLDAMAGEAMOUNT_H

/* What btlCalcHpChange and btlCalcMpChange have in common. */

#include "battle/BtlMainAccess.h"
#include "battle/BtlDamage.h"
#include "battle/BtlEntryA.h"
#include "battle/BtlStatusFlags.h"
#include "battle/BtlBuildSummary.h"
#include "battle/BattleSkillResponseMasks.h"
#include "battle/BtlGlobals.h"
#include "gamedata/ConsumableRecordA.h"
#include "gamedata/SaveSlotRecord.h"
#include "gamedata/SkillDataRecord.h"
#include "util/BitsAndBytes_VariantF_Shard004B.h"
#include "util/Random.h"

/* The number of battle entries; a listed id from here on is a unit in reserve. */
#define BTL_ENTRY_COUNT 0x6D

extern "C" {
s32 demonGetSkillAffinity(u32 owner, s32 skillId);
s32 flagsCountSelectedBits(u16 flags);
}

/* The skill's power, raised by some skills for each ailment of the target. */
static __inline f32 skillPower(const SkillDataRecordA *skill, s32 attackerId, s32 targetId)
{
    f32 power = (f32)skill->damage.power;
    BtlMainStateA *battle = btlGetMainState();
    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(battle, attackerId);
    if (attacker != NULL) {
        BtlCombatantEntryA *target = btlMainFindEntryByListedId(battle, targetId);
        if (target != NULL) {
            BattleEntrySummaryA summary;
            btlEntryBuildSummary(&summary, battle, attacker);
            if (summary.powerPerAilment != 0) {
                s32 ailments = flagsCountSelectedBits(target->data.statusFlags);
                if (ailments != 0) {
                    u16 bonus = summary.powerPerAilment * ailments;
                    if (bonus != 0)
                        power += (f32)(u32)bonus;
                }
            }
        }
    }
    return power;
}

/* Whether the attacker's smirk strengthens the skill (not for a party demon with a negative affinity for it). */
static __inline bool smirkApplies(const BattleEntrySummaryA &summary, const BtlCombatantEntryA *attacker)
{
    if (!summary.smirkEffect || !(attacker->data.statusFlags & BTL_STATUS_SMIRK))
        return false;
    return !(attacker->flags & g_btlSkillResponseMasks.sourceKind) ||
           demonGetSkillAffinity(attacker->data.sourceId, summary.base.skillId) >= 0;
}

/* Damage after the two status bits that change it. */
static __inline s32 applyStatusToDamage(s32 damage, const BtlCombatantEntryA *attacker, const BtlCombatantEntryA *target)
{
    if (attacker->data.statusFlags & BTL_STATUS_DEALS_LESS)
        damage -= damage * 25 / 100;
    if (target->data.statusFlags & BTL_STATUS_TAKES_MORE)
        damage += damage * 25 / 100;
    return damage;
}

/* Damage with its random bonus: up to 15, less for small damage. */
static __inline s32 varyDamage(s32 damage, const BtlMainStateA *battle)
{
    if ((battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc) == 0 && damage > 0 &&
        (battle->markerMasks.bits & g_btlSkillResponseMasks.unk108) == 0 && !(battle->encounter.statusFlags & 0x20000000)) {
        if (damage > 60)
            damage += lcgRandomRange(15);
        else if (damage > 40)
            damage += lcgRandomRange(10);
        else if (damage > 20)
            damage += lcgRandomRange(5);
        else
            damage += lcgRandomRange(3);
    }
    return damage;
}

/* Whether healing restores one point at most. */
static __inline bool healsOnlyOne(const BtlCombatantEntryA *target, s32 targetId)
{
    if (targetId < BTL_ENTRY_COUNT)
        return (target->data.statusFlags & BTL_STATUS_HEALS_ONE) != 0;
    return bitsAt60Test(gameGetSlotRecord(targetId - BTL_ENTRY_COUNT), 3) != 0;
}

#endif

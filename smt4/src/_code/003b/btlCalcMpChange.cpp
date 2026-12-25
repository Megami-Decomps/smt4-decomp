/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlMainAccess.h"
#include "battle/BtlDamage.h"
#include "battle/BtlStatusFlags.h"
#include "battle/BattleEntrySummary.h"
#include "gamedata/FlagBitTests.h"
#include "util/Random.h"
#include "battle/BtlEntryLookup.h"
#include "gamedata/SkillDataLookup.h"
#include "gamedata/ConsumableRecord.h"
#include "gamedata/UnitRecordAccess.h"

extern "C" {
void btlEntryBuildSummary(BattleEntrySummary *info, BtlMainState *battle, BtlEntry *entry);

/* The MP a skill of `attacker` takes from `target` (`wantDamage`) or an item restores to it; -1 when that does not apply.
 * A target id of 109 and up is a unit in reserve. */
s32 btlCalcMpChange(s32 wantDamage, s32 skillId, u32 unused, s32 recordId, f32 rate, s32 attacker, s32 target)
{
    BtlMainState *battle = btlGetMainState();
    const SkillDataRecord *skill = skillDataFindById(skillId);
    ConsumableRecord *record = itemTableGetItemRecord(recordId);
    BtlEntry *attackerEntry = btlMainFindEntryByListedId(battle, attacker);
    BtlEntry *targetEntry = btlMainFindEntryByListedId(battle, target);
    BattleEntrySummary info;
    btlEntryBuildSummary(&info, battle, attackerEntry);
    s32 damage = -1;
    s32 value = -1;
    bool varies = true;     /* the damage gets a random bonus */
    if (!info.mpDrainPercent && info.hpDrainPercent)
        return damage;
    if (skill != NULL) {
        if (skill->rankInfo.rankFlags & SKILL_FLAG_NO_AMOUNT)
            return damage;
        f32 power = (f32)skill->damage.power;
        if (skill->sort.category == 1) {    /* magic; physical skills take no MP */
            if (skill->rankInfo.rankFlags & SKILL_FLAG_HALVES_MP) {
                damage = targetEntry->data.mp / 2;
                varies = false;
            } else if (info.mpDrainPercent) {
                damage = btlCalcMagicDamage(skillId, attacker, target, info.maximumHits, power, rate, info.minimumHits);
                damage /= 3;
                if (damage > 100)
                    damage = 100;
                if (attackerEntry->data.statusFlags & BTL_STATUS_DEALS_LESS)
                    damage -= damage * 25 / 100;
                if (targetEntry->data.statusFlags & BTL_STATUS_TAKES_MORE)
                    damage += damage * 25 / 100;
            }
        }
        if (!(battle->battleMask & 0x40000) && varies && damage > 0 && !(battle->editorMask & (0x40ULL << 32)) &&
            !(battle->encounter.flags & 0x20000000))
            damage += randRange(15);
        if (wantDamage == 0)
            return value;
        if (info.mpDrainPercent && damage > targetEntry->data.mp)
            damage = targetEntry->data.mp;
        return damage;
    }
    if (record == NULL)
        return value;
    if (record->healMp != 0)
        value = record->healMp;
    if (record->curesMp != 0) {
        if (target < 109)
            value = (s32)((f32)((s16)btlFindEntryBlockByMemberId(battle, target)->maxMp * record->curesMp) * 0.01f);
        else
            value = (s32)((f32)((s16)gameGetUnitRecord(target - 109)->maxMp * record->curesMp) * 0.01f);
    }
    if (wantDamage != 0)
        return damage;
    if (target < 109) {
        if ((targetEntry->data.statusFlags & BTL_STATUS_HEALS_ONE) != 0 && value > 1)
            value = 1;
    } else if (flagWordTestBit(gameGetUnitRecord(target - 109), 3) != 0 && value > 1) {
        value = 1;
    }
    return value;
}

} /* extern "C" */

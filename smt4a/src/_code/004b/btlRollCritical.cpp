/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlRolls.h"
#include "code/Code004c_Smt4a.h"

extern "C" void counterIncrementSaturating(BtlMainStateA *battle, BtlUnitDataA *data, s32 index);

/* Looks up the target's passive skills. IV asks them here whether they hide the weakness; Apocalypse ignores them. */
static __inline void lookUpPassives(const BtlCombatantEntryA *target)
{
    btlGetMainState();
    u16 skillIds[10] = {0};
    source4CCopyHalves(target, skillIds);
    for (s32 i = 0; i < 9; i++) {
        if (skillIds[i] != 0)
            dataTable41FindById(skillIds[i]);
    }
}

/* 1 plus what the passive skills of a combatant add to its critical chance. */
static __inline f32 criticalPassiveRate(s32 listedId)
{
    f32 rate = 1.0f;
    BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), listedId);
    if (entry != NULL) {
        s32 bonus = 0;
        u16 skillIds[10] = {0};
        source4CCopyHalves(entry, skillIds);
        for (s32 i = 0; i < 9; i++) {
            if (skillIds[i] == 0)
                continue;
            const Table04ExtraRecord *passive = dataTable41FindById(skillIds[i]);
            if (passive != NULL)
                bonus += passive->rolls.criticalBonus;
        }
        rate += (f32)bonus * 0.01f;
    }
    return rate;
}

/* The result of an attack that is not critical. */
static __inline s32 plainResult(u32 affinity, s32 preview, BtlCombatantEntryA *target)
{
    if ((affinity & BTL_AFFINITY_MARKS_HIT) && !preview)
        target->flags |= g_btlSkillResponseMasks.unk060;
    return affinity & BTL_AFFINITY_RESIST ? BTL_CRITICAL_RESISTED : BTL_CRITICAL_NONE;
}

extern "C" s32 btlRollCritical(u32 skillId, s32 equipmentId, s32 itemId, s32 attackerId, s32 targetId, s32 preview,
                               s32 ignoreSmirk)
{
    BtlMainStateA *battle = btlGetMainState();
    bool physical = false;
    const SkillDataRecordA *skill = skillDataFindById(skillId);
    if (skill != NULL) {
        switch (skill->sort.category) {
        case 0:
            physical = true;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
            return BTL_CRITICAL_NONE;
        }
    }
    const ConsumableRecordA *item = itemTableGetItemRecord(itemId);
    if (item != NULL &&
        (item->hpAmount || item->mpAmount || item->hpPercent || item->mpPercent || (item->cureKind & 0x7F)))
        return BTL_CRITICAL_NONE;

    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlCombatantEntryA *target = btlMainFindEntryByListedId(battle, targetId);
    if (target == NULL)
        return BTL_CRITICAL_NONE;
    const BtlUnitDataA *attackerData = &attacker->data;
    BtlUnitDataA *targetData = &target->data;
    BtlCombatantEntryA *actor = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, btlGetMainState(), actor);
    u32 element = summary.base.element;
    if (element == 0 || element == 1)
        physical = true;
    u32 affinity = btlGetAffinity(attackerId, targetId, element, summary.base.category, -1);

    /* A smirk makes physical and magic attacks critical, unless the target smirks too. */
    bool magic = skill != NULL && skill->sort.category == 1;
    bool smirks = (attackerData->statusFlags & BTL_STATUS_SMIRK) && !(targetData->statusFlags & BTL_STATUS_SMIRK);
    if (!ignoreSmirk && (physical || magic) && smirks && !actingUnitIgnoresSmirk())
        return BTL_CRITICAL_HIT;

    if ((affinity & BTL_AFFINITY_WEAK) && !(targetData->statusFlags & BTL_STATUS_SMIRK)) {
        lookUpPassives(target);
        counterIncrementSaturating(battle, targetData, element);
        return BTL_CRITICAL_WEAKNESS;
    }
    if (skill != NULL) {
        switch (skill->sort.category) {
        case 0:
        case 1:
            if (skill->usability.healing & SKILL_HIGH_ALWAYS_WEAKNESS)
                return BTL_CRITICAL_WEAKNESS;
            break;
        case 2: {
            AilmentList list;
            u32 flags[BTL_AILMENT_SLOTS];
            bool weak = false;
            sysMemClear(list.slots, sizeof(list.slots));
            sysMemClear(flags, sizeof(flags));
            ailmentListFill(&list, skill->usability.target, element, true);
            for (s32 i = 0; i < list.count; i++) {
                flags[i] = ailmentGetHitFlags(attackerId, targetId, list.slots[i], skill->sort.category, -1);
                if ((flags[i] & BTL_AFFINITY_WEAK) && !(targetData->statusFlags & BTL_STATUS_SMIRK)) {
                    lookUpPassives(target);
                    counterIncrementSaturating(battle, targetData, list.slots[i]);
                    weak = true;
                }
            }
            if (weak)
                return BTL_CRITICAL_WEAKNESS;
            break;
        }
        case 8:
            if ((s32)lcgRandomRange(99) < targetData->deathRate &&
                (targetData->statusFlags & (u16)(1 << skill->hpEffect.defeats)))
                return BTL_CRITICAL_FINISHES;
            break;
        }
    }

    if (btlMainFindEntryByListedId(battle, attackerId)->flags & g_btlSkillResponseMasks.unk040)
        return BTL_CRITICAL_HIT;
    if (battle->encounter.statusFlags & BTL_ENCOUNTER_NO_RANDOM)
        return plainResult(affinity, preview, target);
    BattleEntrySummaryA attack;
    btlEntryBuildSummary(&attack, battle, attacker);
    if (!actingUnitIgnoresSmirk()) {
        BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
        if (entry != NULL && entry->properties[BTL_PROPERTY_SURE_ATTACK] > 0 && attack.base.category == 0)
            return BTL_CRITICAL_HIT;
    }
    if (battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc)
        return plainResult(affinity, preview, target);

    if (!physical) {
        if (magic && smirks && !actingUnitIgnoresSmirk())
            return BTL_CRITICAL_HIT;
        return plainResult(affinity, preview, target);
    }
    s32 chance = (s16)attack.base.criticalRate +
                 (s32)statGapBonus(attackerData->luck, targetData->luck, 50.0f, 7.0f, 0.25f) + 1;
    if (chance < 1)
        chance = 1;
    else if (chance > 99)
        chance = 99;
    chance = chance * (s32)(criticalPassiveRate(attackerId) * 100.0f) / 100;
    if (!(attacker->flags & g_btlSkillResponseMasks.demonKind))
        chance = chance * (s32)(btlGetBalanceRow()->partyCriticalRate * 100.0f) / 100;
    if (smirks && !actingUnitIgnoresSmirk())
        chance = 100;
    if (targetData->statusFlags & BTL_STATUS_SMIRK)
        chance = -1;
    if ((s32)lcgRandomRange(99) <= chance)
        return BTL_CRITICAL_HIT;
    s32 value = mapCategoryToDestinationGroup(35);
    BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    if (entry != NULL)
        entry->properties[35] = value;
    return plainResult(affinity, preview, target);
}

/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and memory in every run); the code is not yet. Retail compiles the
 * first switch as a jump table, keeps the arguments in their pushed slots and reads the entries again in most rules. */
#include "battle/btlMain.h"
#include "battle/btlAction.h"
#include "battle/BattleEntrySummary.h"
#include "battle/BattleHelpers_Smt4a.h"
#include "battle/BattleUnitSlot.h"
#include "battle/BtlEntryA.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlSelectTarget.h"
#include "gamedata/AffinityState.h"
#include "gamedata/ConsumableRecordA.h"
#include "util/Random.h"

#define BTL_ENTRY_COUNT 0x6D

extern "C" {

void btlEntryBuildSummary(BattleEntrySummaryA *summary, BtlMainStateA *battle, BtlCombatantEntryA *entry);
void btlActionClassifyTargetSide(BtlMainStateA **owner, const BtlCombatantEntryA *entry, u32 skillId, u32 *side, u32 *scope);
void btlMarkReachableEntries(BtlMainStateA **owner, u32 side);
void btlUnitMarkTargetCandidates(BtlMainStateA **owner, u32 side, u32 scope);
void btlActionRollRandomTargets(BtlMainStateA **owner);
void btlActionMarkRandomTargetableUnit(BtlMainStateA **owner);
void btlAiMarkLowestHpTarget(BtlMainStateA **owner);
void btlAiMarkHighestHpTarget(BtlMainStateA **owner, s32 filter);
void btlAiMarkLowestLevelTarget(BtlMainStateA **owner);
s32 btlAiFilterCandidatesByExclusionChance(BtlMainStateA **owner, s32 *candidates, s32 count, s32 force);

/* Which side an action is aimed at, and how much of it. */
enum { SIDE_PARTY = 0, SIDE_ENEMIES = 1 };
enum { SCOPE_ONE = 0, SCOPE_SIDE = 1, SCOPE_EVERYONE = 2 };

/* The action kinds a target is picked for (BtlUnitDataA.actionKind). */
enum { ACTION_ATTACK = 1, ACTION_SKILL = 2, ACTION_SKILL_B = 3, ACTION_ITEM = 8, ACTION_KIND_B = 0xB };

/* Targets one of the `count` candidates at random, after dropping those that are likely to be passed over. */
static __inline void targetRandomCandidate(BtlMainStateA **owner, s32 *candidates, s32 count)
{
    count = btlAiFilterCandidatesByExclusionChance(owner, candidates, count, 1);
    s32 pick = lcgRandomRange((u16)(count - 1));
    btlUnitGet(owner)->targets[candidates[pick]] = 1;
}

/* Chooses the targets of the action the acting unit has decided on. An action aimed at a whole side targets all of it;
 * for any other, `rule` (enum BtlTargetRule) picks one combatant out of those the action can reach. `remember` keeps the
 * rule and its argument in the unit. */
void btlSelectTargetByRule(BtlMainStateA **owner, u32 rule, u32 argument, s32 remember)
{
    u32 side = SIDE_PARTY;
    u32 scope = SCOPE_ONE;
    BtlUnitA *unit = btlUnitGet(reinterpret_cast<BtlMainStateA **>(g_btlScriptUnit));

    if (remember != 0) {
        unit->targetRule = 0;
        unit->targetRuleArgument = 0;
    }
    switch (unit->data->actionKind) {
    case ACTION_ATTACK: {
        BattleEntrySummaryA summary;
        side = (unit->entry->flags & g_btlAction.entryEnemy) ? SIDE_PARTY : SIDE_ENEMIES;
        btlEntryBuildSummary(&summary, *owner, unit->entry);
        scope = summary.base.targeting != 0 ? SCOPE_SIDE : SCOPE_ONE;
        break;
    }
    case ACTION_SKILL:
    case ACTION_SKILL_B:
        btlActionClassifyTargetSide(owner, unit->entry, unit->data->actionArg, &side, &scope);
        break;
    case ACTION_ITEM: {
        const ConsumableRecordA *item = itemTableGetItemRecord(unit->data->actionArg);
        if (item->skillId != 0) {
            btlActionClassifyTargetSide(owner, unit->entry, item->skillId, &side, &scope);
        } else {
            side = (unit->entry->flags & g_btlAction.entryEnemy) ? SIDE_ENEMIES : SIDE_PARTY;
            scope = (item->groupFlags & 0x80) ? SCOPE_SIDE : SCOPE_ONE;
        }
        break;
    }
    case ACTION_KIND_B:
        side = (unit->entry->flags & g_btlAction.entryEnemy) ? SIDE_ENEMIES : SIDE_PARTY;
        scope = SCOPE_ONE;
        break;
    }

    btlMarkReachableEntries(owner, side);
    if (scope == SCOPE_SIDE || scope == SCOPE_EVERYONE) {
        btlUnitMarkTargetCandidates(owner, side, scope);
        return;
    }

    s32 candidates[BTL_ENTRY_COUNT];
    s32 count = 0;
    const BtlCombatantEntryA *entries = (*owner)->entries;

    switch (rule) {
    case BTL_TARGET_HP_RANK:
        btlActionRollRandomTargets(owner);
        break;
    case BTL_TARGET_RANDOM:
        btlActionMarkRandomTargetableUnit(owner);
        break;
    case BTL_TARGET_LOWEST_HP:
        btlAiMarkLowestHpTarget(owner);
        break;
    case BTL_TARGET_HIGHEST_HP:
        btlAiMarkHighestHpTarget(owner, 1);
        break;
    case BTL_TARGET_LOWEST_MP: {
        s32 lowest = 100000000;
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].data.mp < lowest) {
                candidates[count++] = entries[i].selectionIndex;
                lowest = entries[i].data.mp;
            }
        }
        count = btlAiFilterCandidatesByExclusionChance(owner, candidates, count, 1);
        if (count != 0)
            btlUnitGet(owner)->targets[candidates[count - 1]] = 1;
        else
            btlActionMarkRandomTargetableUnit(owner);
        break;
    }
    case BTL_TARGET_HIGHEST_MP: {
        s32 highest = 0;
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].data.mp > highest) {
                candidates[count++] = entries[i].selectionIndex;
                highest = entries[i].data.mp;
            }
        }
        count = btlAiFilterCandidatesByExclusionChance(owner, candidates, count, 1);
        if (count != 0)
            btlUnitGet(owner)->targets[candidates[count - 1]] = 1;
        else
            btlActionMarkRandomTargetableUnit(owner);
        break;
    }
    case BTL_TARGET_STATUS:
        btlActionMarkRandomStatusTarget(owner, argument);
        break;
    case BTL_TARGET_NOT_STATUS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && !(entries[i].data.statusFlags & (1 << argument)))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_STATUS_B:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && (entries[i].data.statusFlags & (1 << argument)))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_STATUS_B:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && !(entries[i].data.statusFlags & (1 << argument)))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_GUEST:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && (entries[i].flags & g_btlAction.entryGuest))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_GUEST:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && !(entries[i].flags & g_btlAction.entryGuest))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_ID:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].data.id == argument)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_ID:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].data.id != argument)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_SELF:
        btlUnitGet(owner)->targets[btlUnitGet(owner)->id] = 1;
        break;
    case BTL_TARGET_OTHER:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].selectionIndex != btlUnitGet(owner)->id)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_REPELS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_REPEL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_DRAINS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_DRAIN)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NULLS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_NULL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_WEAK:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_WEAK)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_REPELS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_REPEL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_DRAINS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_DRAIN)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_NULLS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_NULL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_WEAK:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_WEAK)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_STAT_RAISED:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].properties[argument] > 0)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_STAT_LOWERED:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].properties[argument] < 0)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_CAN_HURT:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if (entries[i].flags & g_btlAction.entryTargetable) {
                u32 affinity = affinityGetState(entries[i].data.values[argument]);
                if (affinity != AFFINITY_REPEL && affinity != AFFINITY_DRAIN && affinity != AFFINITY_NULL)
                    candidates[count++] = entries[i].selectionIndex;
            }
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_HP_LOST:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                entries[i].data.maxHp - entries[i].data.hp >= (s32)argument)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_HP_PERCENT:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                entries[i].data.hp * 100 / entries[i].data.maxHp <= (s32)argument)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_SLOT_FLAG:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) && entries[i].data.slotFlags[argument] != 0)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_WEAK_OR_NORMAL:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if (entries[i].flags & g_btlAction.entryTargetable) {
                u32 affinity = affinityGetState(entries[i].data.values[argument]);
                if (affinity == AFFINITY_NORMAL || affinity == AFFINITY_WEAK)
                    candidates[count++] = entries[i].selectionIndex;
            }
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_RESISTS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_RESIST)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_RESISTS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_RESIST)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NORMAL:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_NORMAL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_NORMAL:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_NORMAL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_MP_PERCENT:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & g_btlAction.entryTargetable) &&
                entries[i].data.mp * 100 / entries[i].data.maxMp <= (s32)argument)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_LOWEST_LEVEL:
        btlAiMarkLowestLevelTarget(owner);
        break;
    }

    if (remember != 0) {
        unit->targetRule = rule;
        unit->targetRuleArgument = argument;
    }
}

} /* extern "C" */

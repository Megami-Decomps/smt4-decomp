/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and memory in every run); the code is not yet. Retail compiles the
 * side tests as tst/moveq and the first switch as a jump table, and shares one stack slot between the attack's summary and
 * the candidates; the build folds the tests into bic arithmetic and compares the action kinds one by one. */
#include "battle/BtlMainAccess.h"
#include "battle/BattleUnitSlot.h"
#include "battle/BattleEntrySummary.h"
#include "battle/BtlSelectTarget.h"
#include "gamedata/AffinityState.h"
#include "gamedata/ConsumableRecord.h"
#include "util/Random.h"

extern "C" {

void btlEntryBuildSummary(BattleEntrySummary *result, BtlMainState *state, const BtlEntry *entry);
void btlMarkLowestHpUnit(BtlMainState **owner);
void btlMarkHighestHpUnit(BtlMainState **owner);
void btlMarkUnitByHpRank(BtlMainState **owner, s32 rank);
void btlSelectRandomMarkedUnit(BtlMainState **owner);
void btlActionClassifyTargetSide(BtlMainState **owner, const BtlEntry *entry, u32 skillId, u32 *side, u32 *scope);
void btlUnitMarkTargetCandidates(BtlMainState **owner, u32 side, u32 scope);
u32 FUN_003c83e0(void);

/* Which side an action is aimed at, and how much of it. */
enum { SIDE_PARTY = 0, SIDE_ENEMIES = 1 };
enum { SCOPE_ONE = 0, SCOPE_SIDE = 1, SCOPE_EVERYONE = 2 };

/* The action kinds a target is picked for (BtlUnitData.actionKind). */
enum { ACTION_ATTACK = 1, ACTION_SKILL = 2, ACTION_SKILL_B = 3, ACTION_ITEM = 8, ACTION_KIND_B = 0xB };

/* Targets one of the `count` candidates at random. */
static __inline void targetRandomCandidate(BtlMainState **owner, const s32 *candidates, s32 count)
{
    s32 pick = randRange((u16)(count - 1));
    btlUnitGet(owner)->targets[candidates[pick]] = 1;
}

/* Chooses the targets of the action the acting unit has decided on. An action aimed at a whole side targets all of it;
 * for any other, `rule` (enum BtlTargetRule) picks one combatant out of those the action can reach. */
void btlSelectTargetByRule(BtlMainState **owner, u32 rule, u32 argument)
{
    u32 side = SIDE_PARTY;
    u32 scope = SCOPE_ONE;

    switch (btlUnitGet(owner)->data->actionKind) {
    case ACTION_ATTACK: {
        BattleEntrySummary summary;
        side = (btlUnitGet(owner)->entry->flags & BTL_ENTRY_FLAG_ENEMY) ? SIDE_PARTY : SIDE_ENEMIES;
        btlEntryBuildSummary(&summary, *owner, btlUnitGet(owner)->entry);
        scope = summary.targeting != 0 ? SCOPE_SIDE : SCOPE_ONE;
        break;
    }
    case ACTION_SKILL:
    case ACTION_SKILL_B: {
        s32 skillId = btlUnitGet(owner)->data->actionArg;
        btlActionClassifyTargetSide(owner, btlUnitGet(owner)->entry, skillId, &side, &scope);
        break;
    }
    case ACTION_ITEM: {
        const ConsumableRecord *item = itemTableGetItemRecord(btlUnitGet(owner)->data->actionArg);
        if (item->skillId != 0) {
            btlActionClassifyTargetSide(owner, btlUnitGet(owner)->entry, item->skillId, &side, &scope);
        } else {
            side = (btlUnitGet(owner)->entry->flags & BTL_ENTRY_FLAG_ENEMY) ? SIDE_ENEMIES : SIDE_PARTY;
            scope = (item->target & 0x80) ? SCOPE_SIDE : SCOPE_ONE;
        }
        break;
    }
    case ACTION_KIND_B:
        side = (btlUnitGet(owner)->entry->flags & BTL_ENTRY_FLAG_ENEMY) ? SIDE_ENEMIES : SIDE_PARTY;
        scope = SCOPE_ONE;
        break;
    }

    /* Mark every combatant the action can reach. */
    for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
        BtlEntry *entry = &(*owner)->entries[i];
        if (entry->selectionIndex < 0)
            continue;
        if (!(entry->flags & BTL_ENTRY_FLAG_ACTIVE) || (entry->flags & BTL_ENTRY_FLAG_BLOCKED))
            continue;
        if (side == SIDE_ENEMIES) {
            if (entry->flags & BTL_ENTRY_FLAG_ENEMY)
                entry->flags |= BTL_ENTRY_FLAG_TARGETABLE;
        } else if (!(entry->flags & BTL_ENTRY_FLAG_ENEMY)) {
            if (!(entry->flags & BTL_ENTRY_FLAG_GUEST) || FUN_003c83e0())
                entry->flags |= BTL_ENTRY_FLAG_TARGETABLE;
        }
    }

    if (scope == SCOPE_SIDE || scope == SCOPE_EVERYONE) {
        btlUnitMarkTargetCandidates(owner, side, scope);
        return;
    }

    s32 candidates[BTL_ENTRY_COUNT];
    s32 count = 0;
    const BtlEntry *entries = (*owner)->entries;

    switch (rule) {
    case BTL_TARGET_HP_RANK: {
        s32 roll = randRange(99);
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if (entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE)
                count++;
        }
        if (count >= 3) {
            if (roll < 30)
                btlMarkUnitByHpRank(owner, 3);
            else if (roll < 65)
                btlMarkUnitByHpRank(owner, 2);
            else
                btlMarkHighestHpUnit(owner);
        } else if (btlGetMainState()->activeCount.party == 2) {
            if (roll < 40)
                btlMarkUnitByHpRank(owner, 2);
            else
                btlMarkHighestHpUnit(owner);
        } else {
            btlSelectRandomMarkedUnit(owner);
        }
        break;
    }
    case BTL_TARGET_RANDOM:
        btlSelectRandomMarkedUnit(owner);
        break;
    case BTL_TARGET_LOWEST_HP:
        btlMarkLowestHpUnit(owner);
        break;
    case BTL_TARGET_HIGHEST_HP:
        btlMarkHighestHpUnit(owner);
        break;
    case BTL_TARGET_LOWEST_MP: {
        s16 lowest = 10000;
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && entries[i].data.mp < lowest) {
                candidates[count++] = entries[i].selectionIndex;
                lowest = entries[i].data.mp;
            }
        }
        if (count != 0)
            btlUnitGet(owner)->targets[candidates[count - 1]] = 1;
        else
            btlSelectRandomMarkedUnit(owner);
        break;
    }
    case BTL_TARGET_HIGHEST_MP: {
        s16 highest = 0;
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && entries[i].data.mp > highest) {
                candidates[count++] = entries[i].selectionIndex;
                highest = entries[i].data.mp;
            }
        }
        if (count != 0)
            btlUnitGet(owner)->targets[candidates[count - 1]] = 1;
        else
            btlSelectRandomMarkedUnit(owner);
        break;
    }
    case BTL_TARGET_STATUS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && (entries[i].data.statusFlags & (1 << argument)))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_STATUS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && !(entries[i].data.statusFlags & (1 << argument)))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_STATUS_B:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && (entries[i].data.statusFlags & (1 << argument)))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_STATUS_B:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && !(entries[i].data.statusFlags & (1 << argument)))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_GUEST:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && (entries[i].flags & BTL_ENTRY_FLAG_GUEST))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_GUEST:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && !(entries[i].flags & BTL_ENTRY_FLAG_GUEST))
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_ID:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && entries[i].data.id == argument)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_ID:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && entries[i].data.id != argument)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_SELF:
        btlUnitGet(owner)->targets[(u16)btlUnitGet(owner)->index] = 1;
        break;
    case BTL_TARGET_OTHER:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && entries[i].selectionIndex != btlUnitGet(owner)->index)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_REPELS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_REPEL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_DRAINS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_DRAIN)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NULLS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_NULL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_WEAK:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) == AFFINITY_WEAK)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_REPELS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_REPEL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_DRAINS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_DRAIN)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_NULLS:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_NULL)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_NOT_WEAK:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) &&
                affinityGetState(entries[i].data.values[argument]) != AFFINITY_WEAK)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_STAT_RAISED:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && entries[i].stat[argument] > 0)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_STAT_LOWERED:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if ((entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) && entries[i].stat[argument] < 0)
                candidates[count++] = entries[i].selectionIndex;
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    case BTL_TARGET_CAN_HURT:
        for (s32 i = 0; i < BTL_ENTRY_COUNT; i++) {
            if (entries[i].flags & BTL_ENTRY_FLAG_TARGETABLE) {
                u32 affinity = affinityGetState(entries[i].data.values[argument]);
                if (affinity != AFFINITY_REPEL && affinity != AFFINITY_DRAIN && affinity != AFFINITY_NULL)
                    candidates[count++] = entries[i].selectionIndex;
            }
        }
        targetRandomCandidate(owner, candidates, count);
        break;
    }
}

} /* extern "C" */

/* NON_MATCHING: the operands of the level comparison and the addresses of the two flag updates use other registers. */
#include "battle/BtlTalkModule.h"
#include "battle/BtlActionResult.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlTurns.h"
#include "battle/BtlUnitTarget.h"

extern "C" {

enum { FIRST_ENEMY_SLOT = 4, END_ENEMY_SLOT = 54 };

u32 btlReflectQueueSelectionMarks(s32 frame, u32 options, BtlEntry *entry);
void FUN_002569ac(BtlMainState **slots, s32 index);

/* The battle's side of a finished talk: remembers how strong an enemy it was held with, applies the outcome, lets the
 * enemy go and charges the press turns. */
void btlTalkApplyResult(BtlMainState **reference, BtlUnit *unit)
{
    BtlEntry *enemy = btlMainFindEntryByListedId(*reference, (*reference)->talkResult.enemyId);
    if (enemy != NULL && !((*reference)->battleMask & BTL_STATE_OWN_DEMON)) {
        BtlMainState *battle = *reference;
        s32 highest = battle->talkResult.highestLevel;
        s32 level = enemy->data.level;
        if (highest <= level) {
            highest = level;
        }
        battle->talkResult.highestLevel = highest;
    }

    switch ((*reference)->talkResult.outcome) {
    case BTL_TALK_NORMAL:
        break;
    case BTL_TALK_ENEMIES_LEAVE:
        (*reference)->battleMask |= BTL_STATE_ENEMIES_LEAVE;
        break;
    case BTL_TALK_PARTY_ESCAPES:
        unit->data->actionKind = BTL_ACTION_ESCAPE;
        return;
    }

    bool charge = false;
    u32 turnResult = BTL_TURN_NORMAL;
    if ((*reference)->talkResult.outcome == BTL_TALK_NORMAL) {
        switch ((*reference)->talkResult.event) {
        case BTL_TALK_EVENT_ENDED:
            charge = true;
            turnResult = BTL_TURN_TALK;
            break;
        case BTL_TALK_EVENT_BAD:
            charge = true;
            turnResult = BTL_TURN_MISSED;
            break;
        case BTL_TALK_EVENT_GOOD:
            charge = true;
            turnResult = BTL_TURN_CRITICAL;
            break;
        case BTL_TALK_EVENT_FAILED:
            charge = true;
            turnResult = BTL_TURN_TALK_FAILED;
            break;
        case BTL_TALK_EVENT_ACT_AGAIN:
            (*reference)->battleMask |= BTL_STATE_ACT_AGAIN;
            unit->flags |= BTL_UNIT_FLAG_ACTS_AGAIN;
            break;
        }
        BtlMainState *battle = *reference;
        if (battle->talkResult.target == BTL_TALK_TARGET_LEAVES) {
            BtlEntry *leaving = btlMainFindEntryByListedId(battle, battle->talkResult.enemyId);
            if (leaving != NULL) {
                btlReflectQueueSelectionMarks(0, reinterpret_cast<u32>(unit), leaving);
            }
        }
        if (charge) {
            btlQueuePressTurnChange(0, reinterpret_cast<u32>(unit), turnResult, reinterpret_cast<u32>(unit->record), 1);
        }
    }

    BtlMainState *battle = *reference;
    s32 standing = 0;
    for (s32 slot = FIRST_ENEMY_SLOT; slot < END_ENEMY_SLOT; ++slot) {
        if ((battle->entries[slot].flags & BTL_ENTRY_FLAG_ACTIVE) &&
            !(battle->entries[slot].flags & BTL_ENTRY_FLAG_BLOCKED)) {
            ++standing;
        }
    }
    if (standing == 0) {
        battle->actionState.mode = BTL_RESULT_ENEMIES_GONE;
    }
    FUN_002569ac(reference, (*reference)->actionState.index);
    btlEntryValuesCopy(reference, unit);
}

} /* extern "C" */

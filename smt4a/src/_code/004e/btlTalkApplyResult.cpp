/* NON_MATCHING: the 64-bit masks use other registers, and retail's level comparison is the other way round. */
#include "battle/BtlTalkModule.h"
#include "battle/BtlActionResult.h"
#include "battle/BtlEntryA.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlTurns.h"
#include "battle/BattleHelpers.h"

extern "C" {

enum { FIRST_ENEMY_SLOT = 4, END_ENEMY_SLOT = 54, LISTED_COUNT = 109 };

void btlReflectQueueSelectionMarks(s32 frame, u32 options, BtlCombatantEntryA *entry);

/* The battle's side of a finished talk: remembers how strong an enemy it was held with, applies the outcome, lets the
 * enemy go and charges the press turns. */
void btlTalkApplyResult(BtlMainStateA **reference, BtlUnitA *unit)
{
    BtlCombatantEntryA *enemy = btlMainFindEntryByListedId(*reference, (*reference)->talkResult.enemyId);
    if (enemy != NULL && (g_btlAction.ownDemon & (*reference)->stateFlags64.bits) == 0) {
        if (enemy->data.level > (*reference)->talkResult.highestLevel) {
            (*reference)->talkResult.highestLevel = enemy->data.level;
        }
    }

    switch ((*reference)->talkResult.outcome) {
    case BTL_TALK_NORMAL:
        break;
    case BTL_TALK_ENEMIES_LEAVE:
        (*reference)->stateFlags64.bits |= g_btlAction.enemiesLeave;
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
            (*reference)->stateFlags64.bits |= g_btlAction.actAgain;
            unit->flags |= BTL_UNIT_FLAG_ACTS_AGAIN;
            break;
        }
        if ((*reference)->talkResult.target == BTL_TALK_TARGET_LEAVES) {
            BtlCombatantEntryA *leaving =
                btlMainFindEntryByListedId(*reference, (*reference)->talkResult.enemyId);
            if (leaving != NULL) {
                btlReflectQueueSelectionMarks(0, reinterpret_cast<u32>(unit), leaving);
            }
        }
        if (charge) {
            btlQueuePressTurnChange(0, reinterpret_cast<u32>(unit), turnResult, reinterpret_cast<u32>(unit->record), 1);
        }
    }

    s32 standing = 0;
    for (s32 slot = FIRST_ENEMY_SLOT; slot < END_ENEMY_SLOT; slot++) {
        u64 flags = (*reference)->entries[slot].flags;
        if ((g_btlAction.entryActive & flags) != 0 && (g_btlAction.entryBlocked & flags) == 0) {
            standing++;
        }
    }
    if (standing == 0) {
        (*reference)->commandFilter.mode = BTL_RESULT_ENEMIES_GONE;
    }
    btlUnitClearRecordFields(reference, (*reference)->unitRecord.currentSlot);
    for (s32 id = 0; id < LISTED_COUNT; id++) {
        unit->targetStates[id].hp = 0;
        BtlCombatantEntryA *entry = btlMainFindEntryByListedId(*reference, id);
        if (entry != NULL) {
            unit->targetStates[id].hp = entry->data.hp;
            unit->targetStates[id].recoveryPercent = entry->data.maxHp;
        }
    }
}

} /* extern "C" */

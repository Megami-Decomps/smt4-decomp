/* NON_MATCHING: does what retail does (tests/behaviour); the flag masks load in another order, and retail
 * loads each requested main state before it tests the state pointer. */
#include "battle/BtlMainMasks.h"
#include "battle/BtlTurns.h"
#include "battle/BtlUiGlobal.h"
#include "gamedata/GameFlags.h"


/* Counts one more turn, stopping at 255. */
template <typename T>
static __inline void countTurn(T *counter)
{
    *counter = *counter + 1;
    *counter = *counter >= 255 ? 255 : *counter;
}

extern "C" {

void btlUiIdsRefresh(BtlUiA *ui);
void btlUiEndTurn(BtlUiA *ui);
void FUN_004fbf90(s32 id, u32 options);

/* Hands the turn over. After a guest's cut-in the party goes on with a new turn order; otherwise the other side's
 * turn starts (main state 24), and the turn is counted. */
void btlPassTurn(BtlMainStateExtA *battle)
{
    gameFlagSetValue(0x591, 0, 1);
    battle->stateFlags64.bits &= ~g_btlMainMasks.state13;
    battle->stateFlags64.bits &= ~g_btlMainMasks.actAgain;
    battle->stateFlags64.bits &= ~g_btlMainMasks.orderAdvanced;
    battle->stateFlags64.bits &= ~g_btlMainMasks.state48;
    if (battle->guestPresent) {
        BtlCombatantEntryA *guest = btlFindFirstEntryMatchingCategoryAndRequiredMask(battle);
        battle->selectedSlot = reinterpret_cast<PartySlotA *>(guest->data.specialRecord);
    }
    battle->stateFlags64.bits &= ~g_btlMainMasks.state37;
    battle->stateFlags64.bits &= ~g_btlMainMasks.state38;
    bool cutInEnded = false;
    if (battle->stateFlags64.bits & g_btlMainMasks.guestCutIn)
        cutInEnded = true;
    battle->stateFlags64.bits &= ~g_btlMainMasks.guestCutIn;
    battle->stateFlags64.bits &= ~g_btlMainMasks.guestSkill;
    if (cutInEnded) {
        btlAiBuildTurnOrder(battle);
        btlUiIdsRefresh(g_btlUiBlock);
        battle->stateFlags64.bits &= ~g_btlMainMasks.actAgain;
        battle->stateFlags64.bits &= ~g_btlMainMasks.orderAdvanced;
        btlRequestState(12);
        return;
    }

    btlUiEndTurn(g_btlUiBlock);
    if ((battle->stateFlags64.bits & g_btlMainMasks.enemyTurn) == 0) {
        if (battle->commandFilter.availabilityOverride == 2 && battle->commandFilter.overrideTurns > 0)
            battle->commandFilter.overrideTurns--;
        FUN_004fbf90(0, 0);
        battle->stateFlags64.bits |= g_btlMainMasks.enemyTurn;
        battle->stateFlags64.bits &= ~g_btlMainMasks.guestTurn;
        countTurn(&battle->turnCounts.sideTurns);
        if (battle->turnCount >= 0)
            countTurn(&battle->turnCount);
        btlRequestState(24);
        FUN_003eafa0(battle, 1);
        btlClearActiveCombatantActions(battle, 0);
        btlClearPartitionSlotFlags(battle, 1);
        FUN_004c6294();
        countTurn(&battle->partyTurnsTaken);
    } else {
        battle->stateFlags64.bits &= ~g_btlMainMasks.enemyTurn;
        battle->stateFlags64.bits &= ~g_btlMainMasks.guestTurn;
        countTurn(&battle->turnCounts.rounds);
        countTurn(&battle->turnCounts.sideTurns);
        if (battle->turnCount >= 0)
            countTurn(&battle->turnCount);
        btlRequestState(24);
        FUN_003eafa0(battle, 0);
        btlClearActiveCombatantActions(battle, 1);
        btlClearPartitionSlotFlags(battle, 0);
        FUN_004c6294();
    }
}

} /* extern "C" */

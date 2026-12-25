#include "battle/BtlMainAccess.h"
#include "shard/W5_W5Match7_BattleMask.h"
#include "battle/BtlUiGlobal.h"

extern "C" {


void btlUiClearPressTurns(BtlUiA *block);
void btlAiBuildTurnOrder(BtlMainStateA *battle); // declcheck: local (the shared declaration does not compile here or changes this unit)
void btlShowPressTurns(BtlMainStateA *battle, s32 flag); // declcheck: local (the shared declaration does not compile here or changes this unit)

/* Script command: gives the acting side back the press turns its turn began with. */
u32 scrComm_Battle_RestorePressTurns(void)
{
    BtlMainStateA *battle = btlGetMainState();

    battle->pressTurns.solid = battle->pressTurns.startSolid;
    battle->pressTurns.total = battle->pressTurns.startTotal;
    btlUiClearPressTurns(g_btlUiBlock);
    if ((battle->stateFlags64.bits & g_battleMaskPresets.clearView.clearMask) != 0) {
        battle->stateFlags64.bits &= ~g_battleMaskPresets.clearView.clearMask;
        btlAiBuildTurnOrder(battle);
    }
    btlShowPressTurns(battle, 1);
    return 1;
}

} /* extern "C" */

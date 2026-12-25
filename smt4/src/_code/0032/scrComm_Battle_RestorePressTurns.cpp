#include "common.h"
#include "battle/BtlMainAccess.h"
#include "battle/BtlUiGlobal.h"

extern "C" {

extern int battleInitializeTurnOrder(BtlMainState *state); // declcheck: local (the shared declaration does not compile here or changes this unit)
extern int btlShowPressTurns(BtlMainState *state, int arg); // declcheck: local (the shared declaration does not compile here or changes this unit)
extern int btlUiClearPressTurns(BtlUi *block); // declcheck: local (the shared declaration does not compile here or changes this unit)

/* Script command: gives the acting side back the press turns its turn began with. */
u32 scrComm_Battle_RestorePressTurns(void)
{
    BtlMainState *state = btlGetMainState();

    state->pressTurns.solid = state->pressTurns.startSolid;
    state->pressTurns.total = state->pressTurns.startTotal;
    btlUiClearPressTurns(g_btlUiBlock);
    if ((state->battleMask & 0x1000) != 0) {
        state->battleMask &= ~0x1000ULL;
        battleInitializeTurnOrder(state);
    }
    btlShowPressTurns(state, 1);
    return 1;
}

} /* extern "C" */

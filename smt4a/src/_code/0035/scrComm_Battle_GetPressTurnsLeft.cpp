#include "battle/BtlMainAccess.h"
#include "common.h"

extern "C" {


int scrSetResult(s32 value);

/* Script command: the press turns left, blinking or not. */
u32 scrComm_Battle_GetPressTurnsLeft(void)
{
    s16 value = btlGetMainState()->pressTurns.solid;
    BtlMainStateA *state = btlGetMainState();

    if (value < state->pressTurns.total) {
        value = state->pressTurns.total;
    }
    scrSetResult(value);
    return 1;
}

} /* extern "C" */

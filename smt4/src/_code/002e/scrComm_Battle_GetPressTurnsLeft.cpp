#include "battle/BtlMainAccess.h"
#include "common.h"
#include "script/ScriptArgs.h"

extern "C" {

/* Script command: the press turns left, blinking or not. */
u32 scrComm_Battle_GetPressTurnsLeft(void)
{
    s16 value = btlGetMainState()->pressTurns.solid;
    s16 other = btlGetMainState()->pressTurns.total;
    if (other > value) { value = other; }
    scrSetResult(value);
    return 1;
}
}

#include "battle/BtlActionResult.h"
#include "battle/BtlScriptUnitFlags.h"
#include "battle/BtlTurns.h"

extern "C" {


/* Script command: adds (1 to 4) or takes (-1 to -4) press turns; anything else costs a normal action. */
s32 scrComm_Battle_ChangePressTurns(void)
{
    s32 direction = scrGetArg(0);
    s32 kind = BTL_TURN_NORMAL;

    switch (direction) {
    case -4: kind = BTL_TURN_LOSE_4; break;
    case -3: kind = BTL_TURN_LOSE_3; break;
    case -2: kind = BTL_TURN_LOSE_2; break;
    case -1: kind = BTL_TURN_LOSE_1; break;
    case 4: kind = BTL_TURN_GAIN_4; break;
    case 3: kind = BTL_TURN_GAIN_3; break;
    case 2: kind = BTL_TURN_GAIN_2; break;
    case 1: kind = BTL_TURN_GAIN_1; break;
    }
    BtlUnitA *unit = btlUnitGet((BtlMainStateA *const *)g_btlScriptUnit);
    btlQueuePressTurnChange(0, reinterpret_cast<u32>(unit), kind, 0, 1);
    return 1;
}

} /* extern "C" */

#include "battle/BattleUnitSlot.h"
#include "battle/BtlActionResult.h"
#include "battle/BtlTurns.h"

extern "C" {

extern s32 scrGetArg(s32 index);

extern u32 g_btlScriptUnit;

/* Script command: adds (1 to 4) or takes (-1 to -4) press turns; anything else costs a normal action. */
s32 scrComm_Battle_ChangePressTurns(void)
{
    s32 arg = scrGetArg(0);
    s32 kind = BTL_TURN_NORMAL;

    switch (arg) {
    case -4:
        kind = BTL_TURN_LOSE_4;
        break;
    case -3:
        kind = BTL_TURN_LOSE_3;
        break;
    case -2:
        kind = BTL_TURN_LOSE_2;
        break;
    case -1:
        kind = BTL_TURN_LOSE_1;
        break;
    case 4:
        kind = BTL_TURN_GAIN_4;
        break;
    case 3:
        kind = BTL_TURN_GAIN_3;
        break;
    case 2:
        kind = BTL_TURN_GAIN_2;
        break;
    case 1:
        kind = BTL_TURN_GAIN_1;
        break;
    }
    BtlUnit *unit = btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit));
    btlQueuePressTurnChange(0, reinterpret_cast<u32>(unit), kind, 0, 1);
    return 1;
}

} /* extern "C" */

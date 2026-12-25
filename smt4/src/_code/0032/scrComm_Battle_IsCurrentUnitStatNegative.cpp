#include "battle/BtlMainAccess.h"
#include "common.h"
#include "script/ScriptArgs.h"

extern "C" {

extern u8 *btlMainFindActiveEntry(void); // declcheck: local (the shared declaration does not compile here or changes this unit)
extern int scrGetArg(int index);

/* Script command: tests the status counter selected by argument 0 (0 -> slot 7, 1 -> slot 10, 2 -> slot 11) of the current unit. */
u32 scrComm_Battle_IsCurrentUnitStatNegative(void)
{
    int which;
    int slot;
    u8 *unit;

    which = scrGetArg(0);
    slot = 0;
    if (which == 0) {
        slot = 7;
    } else if (which == 1) {
        slot = 10;
    } else if (which == 2) {
        slot = 0xb;
    }
    reinterpret_cast<int>(btlGetMainState());
    unit = btlMainFindActiveEntry();
    if (unit != NULL) {
        scrSetResult((int)*(s16 *)(unit + slot * 2 + 0x72) <= -1);
    } else {
        scrSetResult(0);
    }
    return 1;
}

} /* extern "C" */

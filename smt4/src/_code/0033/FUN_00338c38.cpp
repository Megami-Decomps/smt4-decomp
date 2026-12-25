#include "battle/BattleUnitSlot.h"
#include "shard/W4_Match6_BtlScript.h"
#include "shard/W4_W4Match2_BtlUnits.h"
#include "battle/btlMain.h"
#include "code/Code002b.h"
#include "battle/BattleHelpers.h"

extern "C" {

extern u32 g_btlScriptUnit; /* 0x43427c */

extern u32 btlSupportVoiceChoose(u32 arg, u32 pending);

/* Starts the pending request (state 0) when the script is idle, the scripted unit is free and the script flags allow it. */
void FUN_00338c38(BtlMainState *script)
{
    BtlUnit *unit;

    if (script->encounterControl.rounds == 0 && script->encounterControl.blocked == 0) {
        unit = btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit));
        if (unit == NULL || (unit->flags & BTL_UNIT_FLAG_BUSY_A) == 0) {
            if (unit == NULL || (unit->flags & BTL_UNIT_FLAG_BUSY_B) == 0) {
                if (FUN_002b6ad0() != 0 && btlFindNthActiveSpecialEntry(script, 1) < 0) {
                    if ((script->battleMask & 0x200) == 0) {
                        if ((script->battleMask & 0x8000000) == 0) {
                            script->pending = btlSupportVoiceChoose(0, script->pending);
                            script->battleMask |= 0x8000000;
                        }
                    }
                }
            }
        }
    }
}

}

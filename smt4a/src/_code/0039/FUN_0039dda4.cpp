#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"
#include "battle/BtlGlobals.h"

extern "C" {
s32 scrGetArg(s32 index);
extern u32 g_btlScriptUnit;
void btlQueueActionMessage(s32 kind, u32 unit, u32 effect, s32, s32, s32, s32); // declcheck: local (kept as drafted until this unit is rewritten)
void FUN_004fcffc(s32 kind, u32 unit, BattleRosterRecordA *record, u32 mask);
void FUN_004fdb18(s32 kind, u32 unit, BattleRosterRecordA *record, u32 mask, s32 enabled);

// Apply or remove a roster effect selected by a battle script argument.
u32 FUN_0039dda4(void)
{
    s32 rosterIndex = scrGetArg(0);
    s32 effectIndex = scrGetArg(1);
    s32 enabled = scrGetArg(2);
    u32 unit = reinterpret_cast<u32>(btlUnitGet(reinterpret_cast<BtlMainStateA *const *>(g_btlScriptUnit)));
    if (enabled == 0) {
        FUN_004fcffc(0, unit, &btlGetMainState()->roster[rosterIndex], 1 << effectIndex);
    } else {
        FUN_004fdb18(0, unit, &btlGetMainState()->roster[rosterIndex], 1 << effectIndex, 1);
        if (effectIndex == 4) {
            btlQueueActionMessage(0, unit, 0x1000275, 0, 0, 0, 0);
        } else {
            btlQueueActionMessage(0, unit, 0x100025F, 0, 0, 0, 0);
        }
    }
    return 1;
}
}

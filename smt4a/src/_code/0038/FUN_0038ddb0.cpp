#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "battle/BtlGlobals.h"

extern "C" {
extern u32 g_btlScriptUnit;
s32 scrGetArg(s32 index);
u32 ailmentGetAffinitySlot(u32 category); // declcheck: local (kept as drafted until this unit is rewritten)
u32 btlGetAffinity(s32 unit, u32 options, u32 slot, s32 mode, s32 fallback); // declcheck: local (kept as drafted until this unit is rewritten)
void btlReflectQueueTargetEntryAction(s32 actor, s32 secondary, u32 options, void *target, s32 value, u16 extraId); // declcheck: local (kept as drafted until this unit is rewritten)
u32 FUN_004fdb18(s16 actor, u32 options, BattleRosterRecordA *target, u32 mask, s32 checkStatus);
u32 FUN_004fcffc(s16 actor, u32 options, void *target, u32 mask);
void btlQueueActionMessage(s32 actor, u32 options, void *payload, s32 initializeValue, // declcheck: local (kept as drafted until this unit is rewritten)
                 s32 suppressDuplicate, u32 parameterBits, s32 firstId);

// Queue a script-requested status application/removal and its feedback action.
u32 FUN_0038ddb0(void)
{
    u32 status = scrGetArg(0);
    s32 apply = scrGetArg(1);
    s32 checkResistance = scrGetArg(2);
    u32 options = (u32)btlUnitGet(reinterpret_cast<BtlMainStateA *const *>(g_btlScriptUnit));
    BtlMainStateA *battle = btlGetMainState();
    if (!apply) {
        FUN_004fcffc(0, options, battle->roster, 1u << status);
    } else {
        if (checkResistance &&
            (btlGetAffinity(-1, 0, ailmentGetAffinitySlot(status), 2, -1) & 0x10000)) {
            btlReflectQueueTargetEntryAction(0, 0, options, battle->roster, 4, 0);
            btlQueueActionMessage(0, options, reinterpret_cast<void *>(0x100028c), 0, 1, 0, 0);
        } else {
            FUN_004fdb18(0, options, battle->roster, 1u << status, 1);
            if (status == 4)
                btlQueueActionMessage(0, options, reinterpret_cast<void *>(0x1000275), 0, 0, 0, 0);
            else
                btlQueueActionMessage(0, options, reinterpret_cast<void *>(0x100025f), 0, 0, 0, 0);
        }
    }
    return 1;
}
}

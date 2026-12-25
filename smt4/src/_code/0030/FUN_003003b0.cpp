#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "battle/btlAction.h"
#include "shard/W5_W5Match7_ScriptUnit.h"

extern "C" {
u32 ailmentGetAffinitySlot(u32 status); // declcheck: local (kept as drafted until this unit is rewritten)
u32 btlSkillHitFlags(s32 side, u32 status, s32 kind, u32 mask); // declcheck: local (kept as drafted until this unit is rewritten)
void btlReflectQueueTargetEntryAction(s32 side, s32 actor, ScriptUnit *source, BtlActionRecord *action, s32 kind); // declcheck: local (kept as drafted until this unit is rewritten)
void FUN_00246e24(s32 side, ScriptUnit *source, BtlActionRecord *action, u32 mask, s32 enabled);
void FUN_00246d38(s32 side, ScriptUnit *source, BtlActionRecord *action, u32 mask);
void btlQueueKeyedScalarReflectAction(s32 side, ScriptUnit *source, u32 message, s32 value, s32 option, s32 extra, s32 flags); // declcheck: local (kept as drafted until this unit is rewritten)

// Add or remove one status; optionally handle status immunity before applying it.
u32 FUN_003003b0(void)
{
    u32 status = scrGetArg(0);
    s32 apply = scrGetArg(1);
    s32 checkImmunity = scrGetArg(2);
    ScriptUnit *source = reinterpret_cast<ScriptUnit *>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
    BtlMainState *battle = btlGetMainState();
    if (!apply) {
        FUN_00246d38(0, source, battle->actions, 1u << status);
    } else {
        if (checkImmunity != 0 &&
            (btlSkillHitFlags(0, ailmentGetAffinitySlot(status), 2, ~0u) & 0x10000) != 0) {
            btlReflectQueueTargetEntryAction(0, 0, source, battle->actions, 4);
            btlQueueKeyedScalarReflectAction(0, source, 0x10001EA, 0, 1, 0, 0);
        } else {
            FUN_00246e24(0, source, battle->actions, 1u << status, 1);
            btlQueueKeyedScalarReflectAction(0, source, 0x10001BD, 0, 0, 0, 0);
        }
    }
    return 1;
}
}

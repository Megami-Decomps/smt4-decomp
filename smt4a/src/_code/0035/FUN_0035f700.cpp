#include "battle/BtlMainAccess.h"
#include "code/Code003e.h"
#include "battle/btlMain.h"
#include "shard/W5_W5Match7_ScriptUnit.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"

extern "C" {
BtlCombatantEntryA *btlFindFirstEntryMatchingCategoryAndRequiredMask(void); // declcheck: local (kept as drafted until this unit is rewritten)
s32 jobIsValid(u32 handle);
void btlQueueHit(s32, ScriptUnit *, s32, BattleRosterRecordA *, // declcheck: local (kept as drafted until this unit is rewritten)
    s32, s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void btlQueueActionMessage(s32 side, ScriptUnit *source, u32 message, s32, s32, s32, s32); // declcheck: local (kept as drafted until this unit is rewritten)
void btlQueueKeyedScalarReflectAction(s32 kind, ScriptUnit *source, BattleRosterRecordA *target, s32 flags);

// Damage the current combatant by max-HP percentage; only the auxiliary mode permits defeat.
u32 FUN_0035f700(void)
{
    s32 percentage = scrGetArg(0);
    BtlMainStateA *battle = btlGetMainState();
    BtlCombatantEntryA *entry = btlFindFirstEntryMatchingCategoryAndRequiredMask();
    s32 damage = entry->data.maxHp * percentage / 100;
    ScriptUnit *source = reinterpret_cast<ScriptUnit *>(btlUnitGet(reinterpret_cast<BtlMainStateA *const *>(g_btlScriptUnit)));
    bool defeated = false;
    if (jobIsValid(battle->auxiliaryTask.job) != 0) {
        if (entry->data.hp <= damage)
            defeated = true;
    } else if (entry->data.hp <= damage) {
        damage = entry->data.hp - 1;
    }
    if (entry->ids[0] >= 0) {
        btlSlotManagerResetStates(battle);
        btlQueueHit(0, source, 0, &battle->roster[entry->ids[0]],
            0, damage, -1, -1, entry->data.hp, entry->data.maxHp,
            0, 0, defeated, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1);
        btlQueueActionMessage(0, source, 0x01000257, 0, 0, 0, 0);
        if (defeated)
            btlQueueKeyedScalarReflectAction(25, source, &battle->roster[entry->ids[0]], 0);
    }
    return 1;
}
}

#include "battle/BtlEntry.h"
#include "battle/btlMain.h"
#include "battle/btlScript.h"
#include "battle/BattleUnitSlot.h"
#include "battle/BtlMainAccess.h"

struct ScriptUnit;
extern "C" {
s32 scrGetArg(u32 index);
void btlSlotManagerResetAll(BtlMainState *battle);
void btlQueueHit(s32 actor, ScriptUnit *unit, BtlActionRecord *action, s32 mode, // declcheck: local (the shared declaration does not compile here or changes this unit)
    s32 damage, s32 first, s32 second, s32 hp, s32 maxHp, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void btlQueueKeyedScalarReflectAction(s32 actor, ScriptUnit *unit, void *key, s32 mode, s32 duplicates, // declcheck: local (the shared declaration does not compile here or changes this unit)
    u32 parameter, s32 first);

// Queue damage to the first combatant while keeping at least one HP remaining.
u32 btlScriptDamageFirstCombatantNonlethally()
{
    s32 damage = scrGetArg(0);
    ScriptUnit *unit = reinterpret_cast<ScriptUnit *>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
    btlSlotManagerResetAll(btlGetMainState());
    if (btlGetMainState()->entries[0].data.hp <= damage)
        damage = btlGetMainState()->entries[0].data.hp - 1;
    s32 maxHp = btlGetMainState()->entries[0].data.maxHp;
    s32 hp = btlGetMainState()->entries[0].data.hp;
    btlQueueHit(0, unit, btlGetMainState()->actions, 0, damage, -1, -1,
        hp, maxHp, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1);
    btlQueueKeyedScalarReflectAction(0, unit, reinterpret_cast<void *>(0x1000185), 0, 0, 0, 0);
    return 1;
}
}

#include "battle/BtlMainAccess.h"
#include "code/Code003e.h"
#include "battle/btlMain.h"
#include "shard/W5_W5Match7_ScriptUnit.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"

extern "C" {
u32 btlQueueHit(s32 mode, ScriptUnit *unit, s32 kind, BattleRosterRecordA *roster, // declcheck: local (the shared declaration does not compile here or changes this unit)
    s32 first, s32 damage, s32 target, u32 mask, u32 hp, u32 maxHp,
    s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h,
    s32 i, s32 j, s32 k, s16 l, s32 m, s32 n, s32 o, s32 p);

// Apply scripted damage to the first combatant, clamping it to leave one HP.
u32 btlScriptDamageFirstCombatantNonlethally()
{
    s32 damage = scrGetArg(0);
    ScriptUnit *unit = reinterpret_cast<ScriptUnit *>(btlUnitGet(reinterpret_cast<BtlMainStateA *const *>(g_btlScriptUnit)));
    btlSlotManagerResetStates(btlGetMainState());
    if (btlGetMainState()->entries[0].data.hp <= damage)
        damage = btlGetMainState()->entries[0].data.hp - 1;
    u32 maxHp = btlGetMainState()->entries[0].data.maxHp;
    u32 hp = btlGetMainState()->entries[0].data.hp;
    BattleRosterRecordA *roster = btlGetMainState()->roster;
    btlQueueHit(0, unit, 0, roster, 0, damage, -1, -1, hp, maxHp,
                 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1);
    return 1;
}
}

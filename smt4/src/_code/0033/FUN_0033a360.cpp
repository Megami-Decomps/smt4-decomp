#include "battle/btlUnit.h"
#include "shard/BattleSceneSlots.h"
#include "battle/BattleUnitSlot.h"

extern "C" {

extern u32 g_btlScriptUnit;
extern u32 g_btlAux; // declcheck: local (kept as drafted until this unit is rewritten)

void btlSelectActorCommandMotion(u32 scriptUnit, BtlUnit *unit, s32 mode);
void entryTableInvalidate(u32 table);
void FUN_0023e52c(u32 scriptUnit, BtlUnit *unit, s32 kind, s32 arg3, s32 arg4);
void FUN_003cc944(u32 scriptUnit, BtlUnit *unit, s32 mode);
void modelSetResetSlots(u32 table);
void battleCreateSecondaryModels(u32 table, u32 models);

/* Resets the scene's target slots for the script unit and rebuilds its secondary models. */
void FUN_0033a360(BattleSceneSlots *scene)
{
    BtlUnit *unit = reinterpret_cast<BtlUnit *>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
    s32 i;

    btlSelectActorCommandMotion(g_btlScriptUnit, unit, 1);
    for (i = 0; i < 109; i++) {
        scene->slots[i].primaryId = -1;
        scene->slots[i].secondaryId = -1;
        scene->slots[i].effectId = -1;
    }
    entryTableInvalidate(g_btlAux);
    FUN_0023e52c(g_btlScriptUnit, unit, 5, 0, 1);
    FUN_003cc944(g_btlScriptUnit, unit, 1);
    modelSetResetSlots(g_btlAux);
    battleCreateSecondaryModels(g_btlAux, unit->effectKind);
}

} /* extern "C" */

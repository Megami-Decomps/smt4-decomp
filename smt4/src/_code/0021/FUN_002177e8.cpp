/* NON_MATCHING: damage-call stack arguments use STM/scalar stores instead of retail's STRD pairs, changing constant registers. */
#include "battle/btlAction.h"
#include "battle/BtlEntry.h"
#include "battle/btlMain.h"
#include "shard/W5_W5Match7_ScriptUnit.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/UnitRecordAccess.h"
#include "battle/BtlGlobals.h"

extern "C" {
void btlSlotManagerResetAll(BtlMainState *battle);
void btlQueueHit(s32 channel, ScriptUnit *unit, BtlActionRecord *record, s32 kind, // declcheck: local (kept as drafted until this unit is rewritten)
                  s32 maximum, s32 source, s32 target, s32 current, s32 previousMaximum,
                  s32 a10, s32 a11, s32 a12, s32 a13, s32 a14, s32 a15, s32 a16,
                  s32 a17, s32 a18, s32 a19, s32 a20, s32 a21, s32 a22,
                  s32 a23, s32 a24, s32 a25);
void btlQueueReflectEntryAction(s32 action, ScriptUnit *unit, BtlActionRecord *record, s32 flags);
void objectFlagSetBit(BtlEquip *record, u32 bit);
void btlQueueUniqueScalarAction(s32 channel, ScriptUnit *unit, s32 action, f32 duration);
void btlQueueKeyedScalarReflectAction(s32 channel, ScriptUnit *unit, u32 resource, s32 a4, s32 a5, s32 a6, s32 a7); // declcheck: local (kept as drafted until this unit is rewritten)
void FUN_003ddbcc(s32 channel, ScriptUnit *unit, s32 a3, s32 a4, s32 a5, s32 frames, s32 a7);

// Defeat a battle or reserve unit and queue its sound and visual action sequence.
u32 FUN_002177e8(void)
{
    s32 id = scrGetArg(0);
    ScriptUnit *unit = reinterpret_cast<ScriptUnit *>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
    if (id < BTL_ENTRY_COUNT) {
        BtlActionRecord *record = &btlGetMainState()->actions[id];
        BtlEntry *entry = btlMainFindEntryByListedId(btlGetMainState(), id);
        btlSlotManagerResetAll(btlGetMainState());
        btlQueueHit(0, unit, record, 0, entry->data.maxHp, -1, -1, entry->data.hp,
                      entry->data.maxHp, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1);
        btlQueueReflectEntryAction(0x19, unit, record, 0);
    } else {
        BtlEquip *record = reinterpret_cast<BtlEquip *>(gameGetUnitRecord(id - BTL_ENTRY_COUNT));  /* battle code views unit records as BtlEquip */
        record->hp = 0;
        objectFlagSetBit(record, 1);
        btlQueueUniqueScalarAction(0, unit, 15, 8.0f);
    }
    btlQueueKeyedScalarReflectAction(0, unit, 0x1000178, 0, 0, 0, 0);
    FUN_003ddbcc(0, unit, 0, 1, 2, 180, 3);
    return 1;
}
}

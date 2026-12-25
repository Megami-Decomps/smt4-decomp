#include "battle/BtlMainAccess.h"
#include "common.h"
#include "code/Code003e.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"

struct ResourceUnit { u8 unk00[0x1d0]; };
struct ResourceFlagMasks {
    u64 unk00;
    u64 active; // 0x08
    u8 unk10[0x18];
    u64 excluded; // 0x28
};
extern "C" {
extern ResourceFlagMasks g_btlMessageFlagMasks;
extern u32 g_btlScriptUnit;
s32 scrGetArg(u32);
void btlQueueActionMessage(s32, void *, u32, s32, s32, s32, s32); // declcheck: local (the shared declaration does not compile here or changes this unit)
void btlQueueHit(s32, void *, s32, ResourceUnit *, s32, s32, s32, s32, s32, s32, // declcheck: local (the shared declaration does not compile here or changes this unit)
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

// Queue an MP adjustment for each eligible party member.
u32 scrBattleAdjustPartyMp()
{
    s32 amount = scrGetArg(0);
    s32 mode = scrGetArg(1);
    BtlMainStateA *battle = btlGetMainState();
    void *source = reinterpret_cast<void *>(btlUnitGet(reinterpret_cast<BtlMainStateA *const *>(g_btlScriptUnit)));
    for (s32 slot = 0; slot < 4; ++slot) {
        BtlCombatantEntryA *target = &battle->entries[slot];
        if ((target->flags & g_btlMessageFlagMasks.active) &&
            !(target->flags & g_btlMessageFlagMasks.excluded) && target->ids[0] >= 0) {
            s32 amountToApply = 0;
            switch (mode) {
            case 0: amountToApply = target->data.maxMp * amount / 100; break;
            case 1: amountToApply = target->data.mp * amount / 100; break;
            case 2: amountToApply = amount; break;
            }
            btlSlotManagerResetStates(battle);
            btlQueueHit(0, source, 0, &((ResourceUnit *)battle->unk1ED4)[target->ids[0]], 0, -1, amountToApply,
                          -1, target->data.hp, target->data.maxHp, 0, 0, 0, 0, 1, 0,
                          slot << 3, slot << 3, slot << 3, slot << 3, 1, 0, 1, 1, 0, 1);
            btlQueueActionMessage(0, source, 0x1000257, 0, 0, 0, 0);
        }
    }
    return 1;
}
}

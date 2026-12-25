#include "battle/BtlMainAccess.h"
#include "battle/btlReflect.h"
struct BattleUnit;

extern "C" {

s32 btlStateHasSelectionGateFlag(const BattleUnit* unit); // declcheck: local (the shared declaration does not compile here or changes this unit)

// Create a type-0x41 reflected action and attach its value when battle masks permit.
ReflectAction* btlReflectCreateKind41(s32 id, u32 flags, u32 value)
{
    ReflectAction* action = btlQueueReflectAction(g_btlActionReflect, (s16)id, 0, flags);
    action->kind = 0x41;
    if (btlStateHasSelectionGateFlag(reinterpret_cast<BattleUnit *>(btlGetMainState())) == 0) {
        action->value = value;
    }
    return action;
}
}

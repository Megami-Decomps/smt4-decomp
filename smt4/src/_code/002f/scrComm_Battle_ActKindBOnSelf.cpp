#include "battle/btlUnit.h"
#include "battle/BtlSelectTarget.h"
#include "battle/BattleUnitSlot.h"

extern "C" {

/* AI script command: the unit takes the action of kind 0xB, aimed at itself. */
s32 scrComm_Battle_ActKindBOnSelf(void)
{
    BtlUnit *unit = reinterpret_cast<BtlUnit *>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
    BtlUnitData *data = unit->data;

    data->actionKind = 0xB;
    scrSelectTarget(BTL_TARGET_SELF, 0);
    return 1;
}

} /* extern "C" */

#include "battle/btlUnit.h"
#include "battle/BtlSelectTarget.h"
#include "battle/BtlGlobals.h"

extern "C" {

/* AI script command: the unit takes the action of kind 0xB, aimed at itself. */
s32 scrComm_Battle_ActKindBOnSelf(void)
{
    BtlUnitA *unit = btlUnitGet(reinterpret_cast<BtlMainStateA *const *>(g_btlScriptUnit));
    BtlUnitDataA *data = unit->data;

    data->actionKind = 0xB;
    scrSelectTarget(BTL_TARGET_SELF, 0);
    return 1;
}

} /* extern "C" */

#include "battle/BtlEntryLookup.h"
#include "battle/BtlStatusFlags.h"
#include "code/Code003f_Smt4a.h"

extern "C" {

/* Marks the smirk among the statuses the combatant gains (`gains`) or else loses, unless its data's flag 8 is set. */
void btlTargetMarkSmirk(BtlMainStateA *battle, s32 listedId, s32 gains)
{
    BtlUnitDataA *data = btlFindEntryBlockByMemberId(battle, listedId);

    if ((data->flags & 8) == 0 && data != NULL) {
        if (gains != 0) {
            data->statusGained |= BTL_STATUS_SMIRK;
        } else {
            data->statusLost |= BTL_STATUS_SMIRK;
        }
    }
}

} /* extern "C" */

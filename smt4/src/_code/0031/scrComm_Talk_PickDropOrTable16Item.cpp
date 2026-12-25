#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"
#include "util/Random.h"
#include "gamedata/NkmEnemyLookup.h"
#include "AsdSDK/AsdMemUtil.h"

extern "C" {

/* Script command: an item at random, out of the drops of the demon in argument 0 and section 16. */
u32 scrComm_Talk_PickDropOrTable16Item(void)
{
    enum { CANDIDATE_MAX = 128 };
    const NkmEnemyRecord *record = nkmEnemyFindById((u16)scrGetArg(0));
    u32 candidates[CANDIDATE_MAX];
    memClear(candidates, sizeof(candidates));
    u8 count = 0;
    for (s32 i = 0; i < 3; ++i) {
        u16 item = record->drops[i].value;
        if (item != 0) {
            candidates[count++] = item;
        }
    }

    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_EXTRA_ITEMS);
    const u16 *extra = static_cast<const u16 *>(dataTableGetEntries(table));
    s32 remaining = (s32)dataTableGetCount(table);
    for (; remaining > 0; --remaining, ++extra) {
        u16 item = *extra;
        if (item != 0) {
            candidates[count++] = item;
        }
    }
    scrSetResult(candidates[randNextInRange((u16)(count - 1))]);
    return 1;
}

} /* extern "C" */

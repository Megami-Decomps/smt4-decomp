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
    const NkmEnemyRecordA *record = nkmEnemyFindById((u16)scrGetArg(0));
    u32 candidates[CANDIDATE_MAX];
    sysMemClear(candidates, sizeof(candidates));
    u8 count = 0;
    if (record->choices[0].value != NKM_DROP_NOT_OFFERED && record->choices[0].value != 0) {
        candidates[count++] = record->choices[0].value;
    }
    if (record->choices[1].value != NKM_DROP_NOT_OFFERED && record->choices[1].value != 0) {
        candidates[count++] = record->choices[1].value;
    }
    if (record->choices[2].value != NKM_DROP_NOT_OFFERED && record->choices[2].value != 0) {
        candidates[count++] = record->choices[2].value;
    }

    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_EXTRA_ITEMS);
    const u16 *extra = static_cast<const u16 *>(dataTableGetEntries(table));
    s32 remaining = (s32)dataTableGetCount(table);
    while (remaining > 0) {
        if (*extra != 0) {
            candidates[count++] = *extra;
        }
        --remaining;
        ++extra;
    }
    scrSetResult(candidates[randRange((u16)(count - 1))]);
    return 1;
}

} /* extern "C" */

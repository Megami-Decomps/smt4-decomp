/* NON_MATCHING: the drop and the constant it is compared with are in each other's registers. */
#include "gamedata/NkmEnemyLookup.h"
#include "script/ScriptArgs.h"
#include "util/Random.h"

extern "C" {

/* Script command: one of the drops of the demon in argument 0 at random, -1 when it has none. */
u32 scrComm_Talk_PickEnemyDrop(void)
{
    NkmEnemyRecordA *record = nkmEnemyFindById((u16)scrGetArg(0));
    u32 items[3];
    s32 count = 0;

    for (s32 i = 0; i < 3; ++i) {
        s32 item = record->choices[i].value;
        if (item != NKM_DROP_NOT_OFFERED) {
            items[count] = item;
        }
        if (item != NKM_DROP_NOT_OFFERED && item > 0) {
            count++;
        }
    }
    s32 result = -1;
    if (count > 0) {
        result = items[randRange((u16)(count - 1))];
    }
    scrSetResult(result);
    return 1;
}

} /* extern "C" */

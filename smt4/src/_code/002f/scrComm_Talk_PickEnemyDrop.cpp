#include "script/ScriptArgs.h"
#include "util/Random.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: one of the drops of the demon in argument 0 at random, -1 when it has none. */
u32 scrComm_Talk_PickEnemyDrop(void)
{
    const NkmEnemyRecord *record = nkmEnemyFindById((u16)scrGetArg(0));
    s32 items[3];
    s32 count = 0;

    items[0] = record->drops[0].value;
    if (items[0] > 0) {
        count++;
    }
    items[1] = record->drops[1].value;
    if (items[1] > 0) {
        count++;
    }
    items[2] = record->drops[2].value;
    if (items[2] > 0) {
        count++;
    }
    s32 result = -1;
    if (count > 0) {
        result = items[randNextInRange((u16)(count - 1))]; /* a drop left empty before a filled one can come up as 0 */
    }
    scrSetResult(result);
    return 1;
}

} /* extern "C" */

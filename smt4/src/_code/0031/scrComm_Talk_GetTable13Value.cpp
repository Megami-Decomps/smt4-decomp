#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"

extern "C" {

/* Script command: value `argument 0` of section 13, counted from 1; a number past an end gives the last there. */
u32 scrComm_Talk_GetTable13Value(void)
{
    s32 number = scrGetArg(0);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_STEPS);
    const u16 *values = static_cast<const u16 *>(dataTableGetEntries(table));
    s32 count = dataTableGetCount(table);
    s32 index;

    if (number < 1) {
        index = 1;
    } else {
        if (count < number)
            index = count;
        else
            index = number;
    }
    s32 slot = index - 1;
    scrSetResult(values[slot]);
    return 1;
}

} /* extern "C" */

#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"

extern "C" {

/* Script command: value `argument 0` of section 15. */
u32 scrComm_Talk_GetTable15Value(void)
{
    s32 index = scrGetArg(0);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_VALUES);
    const u16 *values = static_cast<const u16 *>(dataTableGetEntries(table));
    dataTableGetCount(table);

    scrSetResult(values[index]);
    return 1;
}

} /* extern "C" */

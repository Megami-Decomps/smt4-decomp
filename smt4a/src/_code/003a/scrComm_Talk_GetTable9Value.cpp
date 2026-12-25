#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"

extern "C" {

/* Script command: value `argument 1` of row `argument 0` of section 9. */
u32 scrComm_Talk_GetTable9Value(void)
{
    s32 row = scrGetArg(0);
    s32 column = scrGetArg(1);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_SIX_VALUES);
    const TalkSixValueRow *rows = static_cast<const TalkSixValueRow *>(dataTableGetEntries(table));

    scrSetResult(rows[row].values[column]);
    return 1;
}

} /* extern "C" */

#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"

extern "C" {

/* Script command: the second value of a row of section 4. */
u32 scrComm_Talk_GetTable4Second(void)
{
    s32 row = scrGetArg(0);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_PAIRS);
    const TalkPairRow *rows = static_cast<const TalkPairRow *>(dataTableGetEntries(table));

    scrSetResult(rows[row].second);
    return 1;
}

} /* extern "C" */

#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"

extern "C" {

/* Script command: value `argument 1` (0 to 5, else -1) of row `argument 0` of section 14. */
u32 scrComm_Talk_GetTable14Value(void)
{
    s32 row = scrGetArg(0);
    s32 column = scrGetArg(1);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_SIX_VALUES_B);
    const TalkSixValueRow *rows = static_cast<const TalkSixValueRow *>(dataTableGetEntries(table));
    dataTableGetCount(table);
    s32 value = -1;

    switch (column) {
    case 0:
        value = rows[row].values[0];
        break;
    case 1:
        value = rows[row].values[1];
        break;
    case 2:
        value = rows[row].values[2];
        break;
    case 3:
        value = rows[row].values[3];
        break;
    case 4:
        value = rows[row].values[4];
        break;
    case 5:
        value = rows[row].values[5];
        break;
    }
    scrSetResult(value);
    return 1;
}

} /* extern "C" */

#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"

extern "C" {

/* Script command: value `argument 1` (1 to 3, else 0) of row `argument 0` of section 5. */
u32 scrComm_Talk_GetTable5Value(void)
{
    s32 row = scrGetArg(0);
    s32 column = scrGetArg(1);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_TRIPLES);
    const TalkTripleRow *rows = static_cast<const TalkTripleRow *>(dataTableGetEntries(table));
    u16 value = 0;

    switch (column) {
    case 1:
        value = rows[row].values[0];
        break;
    case 2:
        value = rows[row].values[1];
        break;
    case 3:
        value = rows[row].values[2];
        break;
    }
    scrSetResult(value);
    return 1;
}

} /* extern "C" */

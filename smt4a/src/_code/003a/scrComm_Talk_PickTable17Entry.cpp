#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"
#include "util/Random.h"

extern "C" {

/* Script command: a random value of section 17, or of section 18 when argument 0 is set. */
u32 scrComm_Talk_PickTable17Entry(void)
{
    u32 section = TALK_SECTION_RANDOM_ENTRIES;

    if (scrGetArg(0) != 0) {
        section = TALK_SECTION_RANDOM_ENTRIES_B;
    }
    void *table = btlGetTalkTable(btlGetMainState(), section);
    const u16 *values = static_cast<const u16 *>(dataTableGetEntries(table));
    scrSetResult(values[randRange((u16)(dataTableGetCount(table) - 1))]);
    return 1;
}

} /* extern "C" */

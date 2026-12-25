#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"
#include "util/Random.h"

extern "C" {

/* Script command: rolls against the percentages of section 10, 11 or 12 (argument 0 = 1, 2 or 3). Returns the number
 * of the outcome that came up, from 1 on, or 0 when the roll lands past all of them. */
u32 scrComm_Talk_RollTable10To12(void)
{
    s32 section = scrGetArg(0);
    void *table = NULL;

    switch (section) {
    case 1:
        table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_PERCENTAGES_A);
        break;
    case 2:
        table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_PERCENTAGES_B);
        break;
    case 3:
        table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_PERCENTAGES_C);
        break;
    }
    const u16 *percentages = static_cast<const u16 *>(dataTableGetEntries(table));
    s32 count = dataTableGetCount(table);
    s32 roll = randNextInRange(99);
    s32 limit = 0;
    s32 result = 0;
    for (s32 index = 0; index < count; ++index) {
        if (percentages[index] == 0)
            continue;
        limit += percentages[index];
        if (limit > roll) {
            result = index + 1;
            break;
        }
    }
    scrSetResult(result);
    return 1;
}

} /* extern "C" */

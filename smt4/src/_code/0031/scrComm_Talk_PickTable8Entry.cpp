#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"
#include "util/Random.h"

extern "C" {

/* Script command: a random entry of section 8 with the category in argument 0. The section counts single values, two
 * for each entry; a category can have twelve entries at most. */
u32 scrComm_Talk_PickTable8Entry(void)
{
    enum { MATCH_MAX = 12 };
    u32 category = scrGetArg(0);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_CATEGORIES);
    const TalkCategoryRow *entry = static_cast<const TalkCategoryRow *>(dataTableGetEntries(table));
    s32 remaining = dataTableGetCount(table) >> 1;
    u16 matches[MATCH_MAX];
    s32 count = 0;

    for (s32 i = 0; i < remaining; i++, entry++) {
        if (entry->category == category) {
            u16 *match = &matches[count++];
            *match = entry->id;
        }
    }
    s32 pick = randNextInRange((u16)(count - 1));
    scrSetResult(matches[pick]);
    return 1;
}

} /* extern "C" */

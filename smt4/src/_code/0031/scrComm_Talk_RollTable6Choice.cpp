#include "script/ScriptArgs.h"
#include "battle/BtlTables.h"
#include "battle/BtlMainAccess.h"
#include "gamedata/DataTable.h"
#include "util/Random.h"

extern "C" {

/* Script command: picks one of the up to four choices of a row of section 6 with the weights section 7 gives them.
 * Returns its number, 1 to 4 (the unused argument 1 is a leftover), or -1 when the row has none. */
u32 scrComm_Talk_RollTable6Choice(void)
{
    s32 row = scrGetArg(0);
    scrGetArg(1);
    void *table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_CHOICES);
    const TalkChoiceRow *choices = static_cast<const TalkChoiceRow *>(dataTableGetEntries(table));
    dataTableGetCount(table);
    table = btlGetTalkTable(btlGetMainState(), TALK_SECTION_CHOICE_WEIGHTS);
    TalkChoiceRow weights = static_cast<const TalkChoiceRow *>(dataTableGetEntries(table))[row];
    s32 total = 0;
    for (s32 i = 0; i < 4; i++) {
        if (!choices[row].values[i]) {
            weights.values[i] = 0;
        } else {
            total += weights.values[i];
        }
    }

    s32 percentages[4];
    for (s32 i = 0; i < 4; ++i) {
        if (weights.values[i] != 0) {
            percentages[i] = weights.values[i] * 100 / total;
        } else {
            percentages[i] = 0;
        }
    }
    s32 secondLimit = percentages[1] + percentages[0];
    s32 thirdLimit = percentages[2] + secondLimit;
    s32 fourthLimit = percentages[3] + thirdLimit;
    s32 roll = randNextInRange((u16)(fourthLimit - 1));
    s32 result = -1;
    if (percentages[0] > 0 && percentages[0] > roll) {
        result = 1;
    } else if (percentages[1] > 0 && secondLimit > roll) {
        result = 2;
    } else if (percentages[2] > 0 && thirdLimit > roll) {
        result = 3;
    } else if (percentages[3] > 0 && fourthLimit > roll) {
        result = 4;
    }
    scrSetResult(result);
    return 1;
}

} /* extern "C" */

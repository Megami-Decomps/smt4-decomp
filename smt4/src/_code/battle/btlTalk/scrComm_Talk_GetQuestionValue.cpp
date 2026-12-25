#include "script/ScriptArgs.h"
#include "battle/BtlTalkModule.h"
#include "gamedata/DataTable.h"

extern "C" {

/* Script command: value `argument 2` of question `argument 0`: one of the question's own when argument 1 is 0, else one
 * of group `argument 1` (1 to 3). */
u32 scrComm_Talk_GetQuestionValue(void)
{
    s32 row = scrGetArg(0);
    s32 group = scrGetArg(1);
    s32 index = scrGetArg(2);
    void *table = btlTalkGetQuestions(g_btlTalk);
    dataTableGetCount(table);
    const BtlTalkQuestion *questions = static_cast<const BtlTalkQuestion *>(dataTableGetEntries(table));
    u16 value;

    if (group == 0) {
        value = questions[row].values[index];
    } else {
        const u16 *values = questions[row].groups[group - 1];
        value = values[index];
    }
    scrSetResult(value);
    return 1;
}

} /* extern "C" */

/* NON_MATCHING: retail retains extra >=11 remainder-dispatch paths and places the two switches differently; alternate switch lowering may explain these differences. */
#include "battle/BtlTalkModule.h"
#include "gamedata/DataTable.h"
extern "C" {
s32 scrGetArg(u32 index);
void scrSetResult(u32 result);

/* Script command: value `argument 2` of question `argument 0`: one of the question's own (0 to 4) when argument 1 is 0,
 * else one of group `argument 1` (1 to 3): its four flags, then the eleven values of each of its three sets. */
u32 scrComm_Talk_GetQuestionValue(void)
{
    const s32 recordIndex = scrGetArg(0);
    const s32 groupIndex = scrGetArg(1);
    const s32 field = scrGetArg(2);
    u32 result = 0xffffffff;
    void *section = btlTalkGetQuestions(g_btlTalk);
    dataTableGetCount(section);
    const BtlTalkQuestionA *records = static_cast<const BtlTalkQuestionA *>(dataTableGetEntries(section));

    if (groupIndex != 0) {
        const BtlTalkQuestionGroupA *group = &records[recordIndex].groups[groupIndex - 1];
        if (field < 4) {
            result = group->flags[field];
        } else {
            const s32 set = (field - 4) / BTL_TALK_QUESTION_SET_VALUES;
            const s32 component = (field - 4) % BTL_TALK_QUESTION_SET_VALUES;
            switch (component) {
            case 0: result = group->sets[set].values[0]; break;
            case 1: result = group->sets[set].values[1]; break;
            case 2: result = group->sets[set].values[2]; break;
            case 3: result = group->sets[set].values[3]; break;
            case 4: result = group->sets[set].values[4]; break;
            case 5: result = group->sets[set].smallValues[0]; break;
            case 6: result = group->sets[set].smallValues[1]; break;
            case 7: result = group->sets[set].extraValues[0]; break;
            case 8: result = group->sets[set].extraValues[1]; break;
            case 9: result = group->sets[set].words[0]; break;
            case 10: result = group->sets[set].words[1]; break;
            }
        }
    } else {
        const BtlTalkQuestionA *record = &records[recordIndex];
        switch (field) {
        case 0: result = record->values[0]; break;
        case 1: result = record->values[1]; break;
        case 2: result = record->values[2]; break;
        case 3: result = record->category; break;
        case 4: result = record->unk07; break;
        }
    }
    scrSetResult(result);
    return 1;
}
}

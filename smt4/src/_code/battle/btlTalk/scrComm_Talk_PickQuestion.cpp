#include "script/ScriptArgs.h"
#include "battle/BtlTalkModule.h"
#include "gamedata/DataTable.h"
#include "gamedata/GameDataAccess_VariantG.h"
#include "util/Random.h"

extern "C" {

void __aeabi_memset4(void *destination, u32 size, s32 value);

/* Script command: a random question of the tone that is enabled and whose game flag, if it needs one, is set.
 * The list of questions asked already was meant to keep them from coming twice, but nothing enters any in it. */
u32 scrComm_Talk_PickQuestion(void)
{
    enum { QUESTION_MAX = 32 };
    s32 available[QUESTION_MAX];
    s32 candidates[QUESTION_MAX];
    void *table = btlTalkGetQuestions(g_btlTalk);
    s32 count = dataTableGetCount(table);
    const BtlTalkQuestion *questions = static_cast<const BtlTalkQuestion *>(dataTableGetEntries(table));
    s32 candidateCount = 0;

    __aeabi_memset4(candidates, sizeof(candidates), -1);
    for (s32 i = 0; i < count; i++) {
        if (questions[i].enabled != 0) {
            if (questions[i].requiredFlag == 0 || gameFlagIsSet(questions[i].requiredFlag) != 0) {
                candidates[candidateCount] = i;
            }
            candidateCount++;
        }
    }
    s32 availableCount = 0;
    __aeabi_memset4(available, sizeof(available), -1);
    for (s32 i = 0; i < QUESTION_MAX; i++) {
        if (candidates[i] != -1 && g_btlTalk->usedQuestions[candidates[i]] == -1) {
            available[availableCount] = candidates[i];
            availableCount++;
        }
    }
    if (availableCount == 0) {
        availableCount = 1;
    }
    s32 question = available[randNextInRange((u16)(availableCount - 1))];
    g_btlTalk->usedQuestions[question] = -1;
    scrSetResult(question);
    return 1;
}

} /* extern "C" */

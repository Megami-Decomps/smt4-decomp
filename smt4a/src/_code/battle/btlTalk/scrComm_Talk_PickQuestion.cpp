#include "script/ScriptArgs.h"
#include "battle/BtlTalkModule.h"
#include "gamedata/DataTable.h"
#include "gamedata/GameDataAccess_VariantG.h"
#include "util/Random.h"

extern "C" {

void __aeabi_memset4(void *destination, u32 size, s32 value);

/* Script command: a random question of the tone, of the category in argument 0, that is enabled and whose game flag, if
 * it needs one, is set. The list of questions asked already was meant to keep them from coming twice, but nothing
 * enters any in it. */
u32 scrComm_Talk_PickQuestion(void)
{
    enum { QUESTION_MAX = 128 };
    s32 candidates[QUESTION_MAX];
    s32 available[QUESTION_MAX];
    u32 category = scrGetArg(0);
    void *table = btlTalkGetQuestions(g_btlTalk);
    s32 count = dataTableGetCount(table);
    const BtlTalkQuestionA *questions = static_cast<const BtlTalkQuestionA *>(dataTableGetEntries(table));
    s32 candidateCount = 0;

    __aeabi_memset4(candidates, sizeof(candidates), -1);
    for (s32 i = 0; i < count; ++i) {
        if (questions[i].enabled) {
            u32 questionCategory = questions[i].category;
            bool twice = false;
            if (questionCategory == BTL_TALK_CATEGORY_FREQUENT) {
                questionCategory = 0;
                twice = true;
            }
            if (category == questionCategory &&
                (!questions[i].requiredFlag || gameFlagIsSet(questions[i].requiredFlag))) {
                candidates[candidateCount++] = i;
                if (twice)
                    candidates[candidateCount++] = i;
            }
        }
    }
    s32 availableCount = 0;
    __aeabi_memset4(available, sizeof(available), -1);
    for (s32 i = 0; i < QUESTION_MAX; ++i) {
        if (candidates[i] != -1 && g_btlTalk->usedQuestions[candidates[i]] == -1) {
            available[availableCount++] = candidates[i];
        }
    }
    if (!availableCount)
        availableCount = 1;
    s32 question = available[randRange((u16)(availableCount - 1))];
    /* With nothing to ask, `question` is -1 and this overwrites actionArg, the word before the list; so does retail. */
    g_btlTalk->usedQuestions[question] = -1;
    scrSetResult(question);
    return 1;
}

} /* extern "C" */

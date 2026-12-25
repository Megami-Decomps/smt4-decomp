/* NON_MATCHING: retail loads -1 twice, for `tone` and for the memset, where this build keeps one copy. */
#include "battle/BtlTalkModule.h"
#include "battle/BtlEntry.h"
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "code/Code002c_Smt4.h"
#include "sys/RuntimeObjects.h"
#include "battle/BtlUiFade.h"
#include "battle/BtlUiGlobal.h"

extern "C" {

void __aeabi_memset4(void *destination, u32 size, s32 value);
s32 btlTalkJobUpdate(u32 job);

/* Opens the talk of `unit` with the enemy `enemyId`: its work block and the task that steps it. */
void btlTalkCreate(BtlMainState *battle, BtlUnit *unit, s32 mode, s32 enemyId)
{
    jobIsValid(battle->talkTask.job);
    asdDebugTrace("c:\\SMT4\\XRD686\\sdds4\\Patch\\battle\\btlTalk.cpp", 0x29f);
    g_btlTalk = static_cast<BtlTalk *>(asdMemAlloc(0x100, 0x100, 0, sizeof(BtlTalk), 1));
    u32 job = taskCreateDraw((const s8 *)"btlTalk Calc", 2, 0, 0, btlTalkJobUpdate, btlTalkDestroy,
        reinterpret_cast<u32>(battle), reinterpret_cast<void *>(battle->job));
    battle->talkTask.job = job;
    BtlTalk *talk = g_btlTalk;
    talk->battle = battle;
    talk->unit = unit;
    talk->mode = mode;
    talk->enemyId = enemyId;
    talk->effectStep = 0;
    talk->toneLoading = 0;
    talk->tone = -1;
    talk->actionArg = unit->data->actionArg;
    __aeabi_memset4(talk->usedQuestions, sizeof(talk->usedQuestions), -1);
    btlUiPlaySceneFadeOutWhenReady(g_btlUiBlock);
    talk->step = BTL_TALK_LOAD;
}

} /* extern "C" */

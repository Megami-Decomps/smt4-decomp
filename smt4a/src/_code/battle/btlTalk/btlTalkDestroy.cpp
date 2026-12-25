/* Matches with -O2 (requested): built at a lower optimisation level than the game code. */
#include "battle/BtlTalkModule.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "battle/BtlUiGlobal.h"
#include "script/scrScriptProcess.h"
#include "shard/JobWork.h"
#include "sys/RuntimeObjects.h"

extern "C" {

void btlUiRefreshMenuPanel(BtlUiA *ui);

/* Destroy callback of the talk's task: frees its files and its script and brings the battle's UI back. */
void btlTalkDestroy(u32 job)
{
    BtlMainStateA *battle = (BtlMainStateA *)jobGetWork(job);
    BtlTalkA *talk = g_btlTalk;

    if (talk != NULL) {
        btlUiRefreshMenuPanel(g_btlUiBlock);
        if (talk->questionFile != NULL) {
            asdMemFree(talk->questionFile);
            talk->questionFile = NULL;
        }
        if (talk->process != NULL) {
            scrScriptProcessDestroy(talk->process);
            talk->process = NULL;
        }
        if (talk->scriptFile != NULL) {
            asdMemFree(talk->scriptFile);
            talk->scriptFile = NULL;
        }
        if (talk->messageFile != NULL) {
            asdMemFree(talk->messageFile);
            talk->messageFile = NULL;
        }
        asdMemFree(g_btlTalk);
        g_btlTalk = NULL;
    }
    jobStop(battle->talkTask.job, 0);
}

} /* extern "C" */

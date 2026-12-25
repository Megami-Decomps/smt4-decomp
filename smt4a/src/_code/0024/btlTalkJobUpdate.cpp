#include "battle/BtlTalkModule.h"
#include "shard/JobWork.h"

extern "C" {

/* Update callback of the talk's task. */
void btlTalkJobUpdate(u32 job)
{
    jobGetWork(job);
    if (g_btlTalk != NULL) {
        btlTalkStep(g_btlTalk);
    }
}

} /* extern "C" */

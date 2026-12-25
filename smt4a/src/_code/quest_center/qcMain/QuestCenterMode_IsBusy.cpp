/* Polls quest-center shutdown, releasing its work once the task has finished. */
#include "quest_center/qcMainBusy.h"

extern "C" u32 QuestCenterMode_IsBusy(void)
{
    QcWork *work = g_qcMain.work;

    if (work != NULL) {
        if (jobFind(work->task) != 0 || work->done == 0) {
            return 1;
        }
        if (g_qcMain.work != NULL) {
            qcWorkFinalize(g_qcMain.work);
            asdMemFree(g_qcMain.work);
            g_qcMain.work = NULL;
        }
    }
    return 0;
}


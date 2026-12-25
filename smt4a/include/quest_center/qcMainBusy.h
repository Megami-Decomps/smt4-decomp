#ifndef QUEST_CENTER_QCMAINBUSY_H
#define QUEST_CENTER_QCMAINBUSY_H

#include "common.h"
#include "quest_center/qcMain.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "AsdSDK/AsdMemUtil.h"

extern "C" {

int scriptPanelRelease(QuestEntry *entry);
int jobFind(u32 task);                /* nonzero while the task exists */

extern QcGlobalsA g_qcMain;

/* Marks the work done and releases its active entry. */
static __inline void qcWorkFinalize(QcWork *work)
{
    work->done = 1;
    if (work->entry != 0) {
        scriptPanelRelease(work->entry);
        asdOperatorDelete(work->entry);
        work->entry = 0;
    }
}

/* QuestCenterMode_IsBusy as FUN_002de9d8 and FUN_00168d38 inline it: 1 while the task is running or hasn't finished;
 * otherwise frees the work area and returns 0. */
static __inline u32 questCenterIsBusy(void)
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

} /* extern "C" */

#endif

#include "quest_center/qcMainBusy.h"

struct QuestEntry;

extern "C" {


void titleDrawSceneOverlay(QuestEntry *entry);
s32 qcMainRunEntryIfLoaded(void)
{
    if (g_qcMain.work != NULL && g_qcMain.work->entry != 0) {
        titleDrawSceneOverlay((QuestEntry *)g_qcMain.work->entry);
    }
    return 0;
}

} /* extern "C" */

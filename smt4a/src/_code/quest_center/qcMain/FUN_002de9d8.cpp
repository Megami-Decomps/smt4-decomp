#include "quest_center/qcMainBusy.h"

extern "C" {

/* Polls the quest center's shutdown: the current result byte while it is busy, -1 once it has closed. */
s32 FUN_002de9d8(void)
{
    if (questCenterIsBusy()) {
        return (s8)g_qcMain.entryId;
    }
    return -1;
}

} /* extern "C" */

#include "quest_center/qcMainBusy.h"

extern "C" {

u32 FUN_0019196c(QuestEntry *entry, u32 parameter);
u32 itemCategoryHasUsableEntry(QuestEntry *entry);

/* While the quest center is open: whether its entry accepts `parameter` and has a usable item. */
u32 FUN_00168d38(u32 parameter)
{
    if (!questCenterIsBusy()) {
        return 0;
    }
    QcWork *work = g_qcMain.work;
    if (work == NULL) {
        return 0;
    }
    if (work->entry == NULL) {
        return 0;
    }
    if (FUN_0019196c(work->entry, parameter) == 0) {
        return 0;
    }
    return itemCategoryHasUsableEntry(work->entry) != 0 ? 1u : 0u;
}

} /* extern "C" */

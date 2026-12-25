/* NON_MATCHING: 28 lines: retail keeps the entry in r6 and the status+0x400 base in r5 (swapped here), which it reuses
 * for the constant 1, and addresses the record's halfword from status+0x500 instead of a register offset. */
#include "status/StatusDown.h"
#include "camp/Unite/UniteWork.h"

extern "C" {

void buttonHelpSetPreset(u32 preset);
void gridNavigationConfigure(void *window, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* Opens the status-down screen on `entry`, restoring the button help when a selection was showing. */
void FUN_00215a8c(const StatusDownEntry *entry)
{
    StatusDownState *status = g_statusDown;

    if (status->selectedEntry >= 0 && status->tab == 1) {
        s32 scene = FUN_0029ac94();

        if (scene == 13 || scene == 6) {
            buttonHelpSetPreset(0x2F);
        } else {
            buttonHelpSetPreset(0x1F);
        }
    }
    status->selectedEntry = -1;
    StatusDownEntry *selected = &status->entry;
    selected->unk00 = entry->unk00;
    selected->unk04 = entry->unk04;
    selected->unk08 = entry->unk08;
    selected->unk0C = entry->unk0C;
    gridNavigationConfigure(status->window, 7, 7, 1, 0, 1);
    status->listActive = 1;
}

} /* extern "C" */

#include "common.h"
#include "script/ScriptArgs.h"

extern "C" {

extern s32 gameFlagSlotAdvanceCounter(u32 id);
extern s32 eventIsSkipping(void);
extern s32 uiQuestCreate(void);
extern s32 uiQuestOpenDetails(u32 id);
extern s32 uiQuestIsIdle(void);
extern s32 uiQuestClose(void);
extern s32 buttonHelpSetPreset(s32 preset);

/* Script command with a u16 argument: on its first frame it runs gameFlagSlotAdvanceCounter and, unless
 * eventIsSkipping reports one, starts uiQuestOpenDetails. Returns 0 while uiQuestIsIdle says nothing is
 * pending, otherwise sets button help preset 0x92 and returns 1. */
u32 FUN_0031e644(void)
{
    u16 id = scrGetArg(0);

    if (scrGetCommandFrame() == 0) {
        gameFlagSlotAdvanceCounter(id);
        if (eventIsSkipping() != 0) {
            return 1;
        }
        uiQuestCreate();
        uiQuestOpenDetails(id);
    }
    if (uiQuestIsIdle() == 0) {
        return 0;
    }
    uiQuestClose();
    buttonHelpSetPreset(0x92);
    return 1;
}

} /* extern "C" */

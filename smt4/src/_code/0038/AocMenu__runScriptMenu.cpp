/* NON_MATCHING: 6 lines, all in state 0: retail loads the loading mode (3) before it sets the flag bit and
 * moves `this` into r0 after; built sets the bit first. */
#include "classes/AocMenu.h"
#include "addon/aocMain.h"
#include "classes/Obj422214Owner.h"
#include "code/Code0023.h"
#include "common.h"
#include "util/BitsAndBytes.h"
#include "script/ScriptEntry.h"

/* A window operation object: slot 1 releases it, slot 3 hands out its pending event. */
class WindowOperation {
public:
    virtual void slot0();
    virtual void release();
    virtual void slot2();
    virtual RequestParameters getEvent();

    /* 0x04 */ u32 unk04[4];
    /* 0x14 */ u32 contentId;
};

extern "C" {

void aocLoadingTaskStart(u32 *job, s32 mode);
void aocMenuSetButtonHelp(AocMenu *menu, u32 selection, s32 mode);
s32 tableGroupFindEntryIndex(void *table, const char *name);
s32 strIsEmpty(RequestParameters *event);
void jobStopAndClearFlags(u32 *job);
void messageMainFinishWindow(void);
u32 flaggedValueHolderGetTotal(void *holder);
u8 buttonHelpStateIsNot3(void);
u8 sys43e188GetState(void);
u8 messageBannerIsIdle(void);
u32 buttonHelpHasEnabledEntryForId(u32 id);
void eventQueueAddUniqueIfValid(s32 event);
void buttonHelpSetEnabled(u32 mode);

/* Runs one step of the menu: 0 starts the script, 1 waits for input, 2 follows the screen's result, 3-5 chain the follow-up screens. */
void AocMenu::runScriptMenu()
{
    u32 *job = reinterpret_cast<u32 *>(this);
    AocMenuRequest event;
    AocMain *aoc = g_aocMain;
    switch (substep) {
    case 0:
        flags |= 0x10000;
        aocLoadingTaskStart(job, 3);
        scrScriptProcessStartEntry(script, tableGroupFindEntryIndex(tableFile, "aoc_ExeDelete"));
        substep = 1;
        aocMenuSetButtonHelp(this, -1, 0);
        return;
    case 1:
        if (buttonHelpStateIsNot3() != 0 && (flags & 0x200) != 0) {
            scrRunOpcodesStub(script);
            WindowOperation *operation = (WindowOperation *)windowCreateStatusOperation(unk020C, 3);
            window = (AocMenuWindow *)operation;
            operation->contentId = aoc->records[flaggedValueHolderGetTotal(&selection)].contentId;
            substep = 2;
        }
        return;
    case 2: {
        scrRunOpcodesStub(script);
        RequestParameters polled = ((WindowOperation *)window)->getEvent();
        event = polled;
        if (strIsEmpty(&event) != 0) {
            jobStopAndClearFlags(job);
            messageMainFinishWindow();
            substep = 3;
        } else if (byteIsAtLeast100(&event.kind) != 0) {
            jobStopAndClearFlags(job);
            messageMainFinishWindow();
            request = event;
            substep = 9999;
        }
        return;
    }
    case 3:
        if (sys43e188GetState() != 0) {
            scrScriptProcessStartEntry(script, tableGroupFindEntryIndex(tableFile, "aoc_Deleted"));
            buttonHelpSetEnabled(0);
            aocMenuSetButtonHelp(this, 3, 1);
            substep = 4;
        }
        return;
    case 4:
        scrRunOpcodesStub(script);
        if (buttonHelpHasEnabledEntryForId(0x10) != 0) {
            eventQueueAddUniqueIfValid(0x100016d);
            messageMainFinishWindow();
            substep = 5;
        }
        return;
    case 5:
        if (sys43e188GetState() != 0 && messageBannerIsIdle() != 0) {
            aocMenuChangeStep(this, 10);
        }
        return;
    case 9999:
        aocMenuFollowResult(this, 5, 3);
        return;
    }
}
}

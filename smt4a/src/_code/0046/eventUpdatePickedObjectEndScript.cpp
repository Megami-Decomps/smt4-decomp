#include "common.h"
#include "shard/W9_W9Match8_WorkRecords.h"
#include "test/BustupViewer.h"

extern "C" {
s32 padQueryLogicalKey(s32, s32);
s32 buttonHelpSetPreset(s32);
s32 buttonHelpTeardownSlots(void);
s32 slotSetRequest(s32, s32, s32);
s32 msgWindowReset(void);
s32 buttonHelpSetPanelState(s32);
s32 pickObjStart(PickObjectEndPrefixA *, const char *);
s32 scrRunOpcodesStub(u32);
s32 messageMainIsWindowActive(void);
s32 screenFadeIsBusy(void);
}

extern "C" void eventUpdatePickedObjectEndScript(PickObjectEndPrefixA *object)
{
    switch (object->phase) {
    case 0:
        pickObjStart(object, "qc_end");
        buttonHelpSetPreset(0xa0);
        ++object->phase;
        return;

    case 1:
        buttonHelpSetPanelState(0);
        if (scrRunOpcodesStub(*object->script) == 2) {
            slotSetRequest(0, 10, 0xff);
            slotSetRequest(1, 10, 0xff);
            buttonHelpTeardownSlots();
            ++object->phase;
            return;
        }
        if (padQueryLogicalKey(1, 1) != 0 &&
            messageMainIsWindowActive() != 0) {
            msgWindowReset();
        }
        return;

    case 2:
        if (screenFadeIsBusy() == 0 && buttonHelpStateIsNot3() != 0) {
            object->state = 0x12;
            object->phase = 0;
        }
        return;

    default:
        return;
    }
}

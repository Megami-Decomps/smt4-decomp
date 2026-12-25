#include "common.h"

struct CampCecCompletionState {
    u32 active;  // 0x00
    u32 unk04;   // 0x04
    u32 counter; // 0x08
};

struct CampCecEditController {
    u8 unk000[0x144]; // 0x000
    CampCecCompletionState completion; // 0x144
};

extern "C" {
s32 campCecEditIsOpen();
s32 campCecEditHasConfirmFlag();
void stateAtF4Destroy();
void buttonHelpSetPreset(u32);
void partyPanelRefreshFromSlotTable();
void campCecEditCreate(s32);

// Poll the edit confirmation, tear it down on acceptance and refresh the party panel.
u32 campCecEditPollConfirmation(CampCecEditController* controller)
{
    u32 result = 0;
    switch (campCecEditIsOpen()) {
    case 0:
        campCecEditCreate(0);
        break;
    default:
        if (campCecEditHasConfirmFlag() != 0) {
            stateAtF4Destroy();
            buttonHelpSetPreset(0x10d);
            controller->completion.active = 1;
            controller->completion.counter = 0;
            partyPanelRefreshFromSlotTable();
            result = 3;
        }
        break;
    }
    return result;
}
}

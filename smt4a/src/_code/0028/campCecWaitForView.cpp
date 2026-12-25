#include "shard/W6_W6Match4_CampCecResumeState.h"

extern "C" {
u32 campCecViewExists();
u32 campCecViewIsDone();
void campCecViewDestroy();
void buttonHelpSetPreset(u32 preset);
void partyPanelRefreshFromSlotTable();
void campCecViewCreate();

u32 campCecWaitForView(CampCecResumeState *state)
{
    u32 result = 0;
    switch (campCecViewExists()) {
    case 0:
        campCecViewCreate();
        break;
    default:
        if (campCecViewIsDone()) {
            campCecViewDestroy();
            buttonHelpSetPreset(0x10d);
            state->state = 1;
            state->unk14c = 0;
            partyPanelRefreshFromSlotTable();
            result = 3;
        }
        break;
    }
    return result;
}
}

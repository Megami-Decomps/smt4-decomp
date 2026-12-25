#include "shard/W6_W6Match4_CampCecResumeState.h"

extern "C" {
u8 campCecRankingExists(void);
u8 campCecRankingIsDone(void);
void campCecRankingDestroy(void);
void buttonHelpSetPreset(u32 preset);
void partyPanelRefreshFromSlotTable(void);
void campCecRankingCreate(void);

u32 campCecRankingWaitAndResume(CampCecResumeState* work)
{
    u32 result = 0;
    switch (campCecRankingExists()) {
    case 0:
        campCecRankingCreate();
        break;
    default:
        if (campCecRankingIsDone()) {
            campCecRankingDestroy();
            buttonHelpSetPreset(0x10d);
            work->state = 1;
            work->unk14c = 0;
            partyPanelRefreshFromSlotTable();
            result = 3;
        }
        break;
    }
    return result;
}
}

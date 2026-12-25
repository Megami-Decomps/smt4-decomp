#include "ui/ButtonHelp.h"
#include "map/mapDepart.h"
#include "game/GameStateA.h"

extern "C" {
s32 gameFlagIsSet(u32 flag);
s32 playerCanAffordRecoverySkill();
void buttonHelpSetPreset(u32 preset);

// Play blocked, unavailable or successful action feedback according to map mode and story flags.
void uiPlayGatedActionFeedback()
{
    if ((g_gameState.mapId == 5 && g_gameState.areaId == 12) ||
        !gameFlagIsSet(0x49a) || (gameFlagIsSet(12) && !gameFlagIsSet(16))) {
        buttonHelpSetPreset(0xd3);
        return;
    }
    if (playerCanAffordRecoverySkill()) {
        if (g_gameState.mapId == 101) {
            buttonHelpSetPreset(0x105);
            buttonHelpSelectSlot(0, 19, 89, 1);
            buttonHelpSelectSlot(1, 0, 0, 1);
            return;
        }
        buttonHelpSetPreset(0x104);
        buttonHelpSelectSlot(0, 19, 89, 1);
        buttonHelpSelectSlot(1, 0, 0, 1);
        return;
    }
    if (g_gameState.mapId >= 100)
        buttonHelpSetPreset(0xd2);
    else
        buttonHelpSetPreset(0x41);
}
}

/* NON_MATCHING: armcc inserts one padding NOP before the shared preset call. */
#include "ui/ButtonHelp.h"
#include "common.h"
#include "game/GameStateA.h"

extern "C" {

void buttonHelpSetPreset(u32 preset);
s32 gameFlagIsSet(u32 flag);
s32 sub68OwnerCall2(void);
void sub68OwnerCall3(void);
void naviMainEnterState4IfActive(void);
void commonBgStopChildAndBeginTransition(void);
void commonBgReset(void);
s32 playerCanAffordRecoverySkill(void);

/* Opens (nonzero) or updates/closes (zero) the map pause menu: selects the button-help preset, resets the
 * background and restores the field when the menu closes. */
void FUN_003a2278(s32 open)
{
    if (open) {
        if (g_gameState.menuOpen)
            return;
        g_gameState.menuOpen = 1;
        naviMainEnterState4IfActive();
        commonBgStopChildAndBeginTransition();
        buttonHelpSetPreset(0x92);
        return;
    }
    if (g_gameState.menuOpen) {
        g_gameState.menuOpen = 0;
        if (!gameFlagIsSet(0x49A))
            commonBgStopChildAndBeginTransition();
        else
            commonBgReset();
        if (gameFlagIsSet(12) && !gameFlagIsSet(16))
            commonBgStopChildAndBeginTransition();
        sub68OwnerCall3();
        return;
    }
    s32 pendingPreset = -1;
    if (sub68OwnerCall2()) {
        sub68OwnerCall3();
    } else {
        if ((g_gameState.mapId == 5 && g_gameState.areaId == 12) || !gameFlagIsSet(0x49A)) {
            pendingPreset = 0xD3;
        } else if (gameFlagIsSet(12) && !gameFlagIsSet(16)) {
            buttonHelpSetPreset(0xD3);
        } else if (playerCanAffordRecoverySkill()) {
            if (g_gameState.mapId != 0x65) {
                buttonHelpSetPreset(0x104);
                buttonHelpSelectSlot(0, 0x13, 0x59, 1);
                buttonHelpSelectSlot(1, 0, 0, 1);
            } else {
                buttonHelpSetPreset(0x105);
                buttonHelpSelectSlot(0, 0x13, 0x59, 1);
                buttonHelpSelectSlot(1, 0, 0, 1);
            }
        } else {
            pendingPreset = g_gameState.mapId >= 100 ? 0xD2 : 0x41;
        }
    }
    if (pendingPreset >= 0)
        buttonHelpSetPreset(pendingPreset);
    if (gameFlagIsSet(12) && !gameFlagIsSet(16))
        commonBgStopChildAndBeginTransition();
}

} /* extern "C" */

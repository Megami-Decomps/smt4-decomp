#include "shard/W5_W5Match7_UiQuest.h"
#include "game/GameStateA.h"
#include "shard/W5_W5Match7_SceneState.h"

extern "C" int buttonHelpSetPreset(s32 preset);
extern "C" UiQuestApoc *questUiGetInstance(UiQuestApoc *const *instance);

/* Play the sound associated with the current quest-choice menu. */
extern "C" void questUiPlaySelectionSound(void)
{
    UiQuestApoc *menu = g_uiQuest;
    s32 count = questUiGetInstance(&g_uiQuest)->listState.count;
    if (menu->unk90c) {
        if (g_gameState.alternateNaviMap) {
            if (count == 2) {
                if (menu->listState.selection == 0) {
                    buttonHelpSetPreset(0x10F);
                }
                if (menu->listState.selection == 1) {
                    buttonHelpSetPreset(0x110);
                }
            }
        } else if (count == 2) {
            if (menu->listState.selection == 0) {
                buttonHelpSetPreset(0xD7);
            }
            if (menu->listState.selection == 1) {
                buttonHelpSetPreset(0xD6);
            }
        }
    } else {
        if (count == 2) {
            if (menu->listState.selection == 0) {
                buttonHelpSetPreset(0xD7);
            }
            if (menu->listState.selection == 1) {
                buttonHelpSetPreset(0xD6);
            }
        }
        if (menu->listState.count == 3) {
            if (menu->listState.selection == 0) {
                buttonHelpSetPreset(0xD8);
            }
            if (menu->listState.selection == 1) {
                buttonHelpSetPreset(0xD9);
            }
            if (menu->listState.selection == 2) {
                buttonHelpSetPreset(0xDA);
            }
        }
    }
}

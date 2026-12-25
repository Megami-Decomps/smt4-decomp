#include "ui/ButtonHelp.h"
#include "ui/PartyPanelStateA.h"
#include "code/Code002c.h"
#include "code/Code0037.h"
#include "shard/W4_Match1b_RegisteredHandle.h"

extern "C" {

void buttonHelpSetPreset(u32 preset);
s32 partyPanelIsTransitionDone(void);
s32 partyPanelGetSelectedDemonId(void);
s8 FUN_0022e714(void);
s32 campCecHasObject(void);
s32 FUN_002f1964(void);
s32 gameFlagIsSet(u32 flag);

/* Plays the sound of the party panel's confirm / cancel / move input and updates the button help. */
void partyPanelPlayInputCue(void)
{
    PartyPanelStateA *panel = g_partyPanel;
    gameGlobalsGetBlock1390();
    u8 page = panel->panelState;
    bool subPage = true;
    if (page == 0 || page == 1 || page == 0xc || page == 0xd || page == 0xe) {
        subPage = false;
    }
    s32 confirmed = partyPanelIsTransitionDone();
    s32 demonId = partyPanelGetSelectedDemonId();
    if (confirmed != 0) {
        if (subPage) {
            if (panel->panelState != 0x10) {
                if (panel->alternate != 0)
                    buttonHelpSetPreset(0x1e);
                else
                    buttonHelpSetPreset(0x1d);
            } else {
                if (panel->alternate != 0)
                    buttonHelpSetPreset(0xba);
                else
                    buttonHelpSetPreset(0xb9);
            }
        } else if (panel->panelState == 0xc && gameFlagIsSet(0x401) != 0) {
            if (panel->alternate != 0)
                buttonHelpSetPreset(0xc1);
            else
                buttonHelpSetPreset(0xc0);
        } else {
            if (panel->alternate != 0) {
                if (panel->layoutMode == 0) {
                    buttonHelpSetPreset(0x1c);
                } else if (panel->layoutMode == 1) {
                    buttonHelpSetPreset(0x28);
                }
            } else if (panel->layoutMode == 0) {
                buttonHelpSetPreset(0x1b);
            } else if (panel->layoutMode == 1) {
                buttonHelpSetPreset(0x27);
            }
        }
    } else if (demonId < 0) {
        u32 sound;
        if (subPage) {
            if (panel->panelState != 0x10) {
                sound = panel->alternate != 0 ? 0x26 : 0x25;
            } else {
                sound = panel->alternate == 0 ? 0xbc : 0xbd;
            }
        } else if (panel->panelState == 0xc && gameFlagIsSet(0x401) != 0) {
            sound = panel->alternate != 0 ? 0xc5 : 0xc4;
        } else if (panel->alternate != 0) {
            sound = 0x26;
        } else {
            sound = 0x25;
        }
        buttonHelpSetPreset(sound);
    } else if (subPage) {
        if (panel->sceneState != 0x19 || FUN_002f1964() == 0) {
            if (panel->alternate != 0)
                buttonHelpSetPreset(0x24);
            else
                buttonHelpSetPreset(0x23);
        }
    } else {
        if (panel->panelState != 0xc) {
            if (panel->alternate == 0) {
                if (panel->layoutMode == 0) {
                    buttonHelpSetPreset(0x21);
                } else if (panel->layoutMode == 1) {
                    buttonHelpSetPreset(0x27);
                }
            } else {
                if (panel->layoutMode == 0) {
                    buttonHelpSetPreset(0x22);
                } else if (panel->layoutMode == 1) {
                    buttonHelpSetPreset(0x28);
                }
            }
        } else {
            if (panel->alternate != 0)
                buttonHelpSetPreset(0xc3);
            else
                buttonHelpSetPreset(0xc2);
        }
        if (FUN_0022e714() != 0 && campCecHasObject() != 0) {
            if (panel->alternate != 0)
                buttonHelpSetPreset(0xce);
            else
                buttonHelpSetPreset(0xe5);
        }
    }
    if (panel->disabled != 0) {
        buttonHelpSelectSlot(3, 0x12, 0, 1);
        return;
    }
    if (buttonHelpGetEntryValue(3) != 0) {
        return;
    }
    buttonHelpSelectSlot(3, 3, 0xb, 1);
}
} /* extern "C" */

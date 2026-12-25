#include "battle/btlMain.h"
#include "shard/W6_W6Match8_StatGrowth.h"
#include "battle/BtlGlobals.h"

extern "C" {
void buttonHelpSetPreset(u32 preset);
s32 gameFlagIsSet(u32 id);

/* Play the menu confirmation cue for the current battle state. */
void battleSelectButtonHelpPreset(s32 alternate)
{
    const BtlMainStateA *battle = g_btlMain.state;
    if ((battle->stateFlags64.bits & g_btlMain.partyTarget.mask) ||
        (battle->stateFlags64.bits & g_btlMain.transition.mask)) {
        if (gameFlagIsSet(0x525)) {
            buttonHelpSetPreset(0xe6);
            return;
        }
        if ((s32)gameDataFlagTestBit(0x10)) {
            buttonHelpSetPreset(0xb5);
            return;
        }
        buttonHelpSetPreset(0xb6);
        return;
    }
    if (gameFlagIsSet(0x525)) {
        buttonHelpSetPreset(0xe7);
        return;
    }
    if ((s32)gameDataFlagTestBit(0x10)) {
        if ((s32)gameDataFlagTestBit(0x7f)) {
            if (alternate) {
                buttonHelpSetPreset(0x36);
                return;
            }
            buttonHelpSetPreset(0x37);
            return;
        }
        if (alternate) {
            buttonHelpSetPreset(0xc8);
            return;
        }
        buttonHelpSetPreset(0xae);
        return;
    }
    if ((s32)gameDataFlagTestBit(0x7f)) {
        if (alternate) {
            buttonHelpSetPreset(0x38);
            return;
        }
        buttonHelpSetPreset(0x39);
        return;
    }
    if (alternate) {
        buttonHelpSetPreset(0xc9);
        return;
    }
    buttonHelpSetPreset(0xaf);
}
} /* extern "C" */

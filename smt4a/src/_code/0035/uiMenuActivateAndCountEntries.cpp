#include "common.h"
#include "AsdSDK/Source/Util/AsdListBox.h"
#include "code/Code002a.h"

extern "C" {

struct MenuItem { u8 data[100]; };
struct MenuState {
    /* 0x0000 */ u8 unk0000[0x3890];
    /* 0x3890 */ u32 selectedIndex;
    /* 0x3894 */ u8 unk3894[0x12];
    /* 0x38a6 */ s16 count;  /* number of ids[] in use (>= 0) */
    /* 0x38a8 */ s16 ids[4];
    /* 0x38b0 */ u8 unk38b0[3];
    /* 0x38b3 */ u8 active;
    /* 0x38b4 */ u8 unk38b4[8];
    /* 0x38bc */ MenuItem items[1];
};
void battleSelectButtonHelpPreset(s32 enabled);
void btlCommandMenuEnterMode(MenuState *menu, s32 kind, s32 enabled);

/* Activates the menu, counts its used entries, refreshes the button help and switches to state 14. */
void uiMenuActivateAndCountEntries(MenuState *menu)
{
    menu->active = 1;
    menu->count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (menu->ids[i] >= 0) {
            menu->count++;
        }
    }
    if (buttonHelpIsStateActive() == 0) {
        battleSelectButtonHelpPreset(listCursorGetRowOfChildIfUnblocked(&menu->items[menu->selectedIndex]) == 0);
    }
    btlCommandMenuEnterMode(menu, 14, 1);
}

} /* extern "C" */

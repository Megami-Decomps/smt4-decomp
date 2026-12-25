#include "shard/Shard0032.h"

extern "C" {

extern u32 buttonHelpGetValue(void);
extern void buttonHelpSetPreset(u32 preset);
extern void btlCommandMenuEnterMode(Menu32 *menu, s32 value, s32 flag);

void menu32PlayCursorSeAndSelect(Menu32 *menu)
{
    buttonHelpSetPreset(buttonHelpGetValue());
    btlCommandMenuEnterMode(menu, menu->unk3880, 1);
}

} /* extern "C" */

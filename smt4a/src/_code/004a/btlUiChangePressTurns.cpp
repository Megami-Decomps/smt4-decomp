#include "battle/BtlUiGlobal.h"
#include "battle/BtlStatusPanelA.h"
#include "battle/BtlTurns.h"

extern "C" {
/* Changes the row of press-turn icons with an animation. */
void btlUiChangePressTurns(void *unused, s32 iconChange, s32 blinkingChange)
{
    statusPanelStartRowChange((StatusPanel *)&g_btlUi.ui->objA, iconChange, blinkingChange);
}
}

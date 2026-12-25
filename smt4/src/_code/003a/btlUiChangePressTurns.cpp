#include "battle/BtlUiGlobal.h"
#include "code/Code003a_Smt4.h"

extern "C" {

void spriteRowListChange(BtlUiObjA *obj);


/* Changes the row of press-turn icons with an animation. */
void btlUiChangePressTurns(BtlUi *unused, s8 iconChange, s8 blinkingChange)
{
    spriteRowListChange(&g_btlUi.ui->objA);
}

} /* extern "C" */

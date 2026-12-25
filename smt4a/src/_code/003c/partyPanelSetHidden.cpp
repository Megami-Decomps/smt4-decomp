#include "ui/PartyPanelStateA.h"

extern "C" {

/* Hides the party panel when `visible` is zero and shows it otherwise. */
void partyPanelSetHidden(s32 visible)
{
    if (g_partyPanel != NULL) {
        partyPanelApplyVisible(g_partyPanel, visible);
    }
}

} /* extern "C" */

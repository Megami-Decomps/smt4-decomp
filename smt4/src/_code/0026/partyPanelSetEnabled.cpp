#include "ui/PartyPanelState.h"

extern "C" {

/* Shows or hides the party panel if it exists. */
void partyPanelSetEnabled(s32 enabled)
{
    if (g_partyPanel != NULL) {
        partyPanelApplyVisible(g_partyPanel, enabled);
    }
}

} /* extern "C" */

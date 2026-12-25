#include "common.h"
#include "game/GameGlobalsRef.h"

/* The game object's own setter, inlined into the wrapper: retail loads the object again for the second store. */
static __inline void gameObjectSetSelected(GameData *game, u8 value)
{
    if (value == 7) {
        game->selectionWasSeven = 1;
        value = 3;
    } else {
        game->selectionWasSeven = 0;
    }
    game->unk1E67 = value;
}

extern "C" {

/* Stores `value` (7 is stored as 3) and whether it was 7. */
void gameGlobalsSetSelected(u8 value)
{
    gameObjectSetSelected(g_gameGlobals.data, value);
}

} /* extern "C" */

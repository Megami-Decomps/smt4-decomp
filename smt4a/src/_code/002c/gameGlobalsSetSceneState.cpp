#include "common.h"
#include "game/GameGlobalsRef.h"

/* The game object's own setter, inlined into the wrapper: retail loads the object again for the second store. */
static __inline void gameObjectSetSelected(ObjB *game, u8 value)
{
    if (value == 8) {
        game->selectionWasEight = 1;
        value = 3;
    } else {
        game->selectionWasEight = 0;
    }
    game->unk2018 = value;
}

extern "C" {

/* Stores `value` (8 is stored as 3) and whether it was 8. */
void gameGlobalsSetSceneState(u8 value)
{
    gameObjectSetSelected(g_gameGlobals.instance, value);
}

} /* extern "C" */

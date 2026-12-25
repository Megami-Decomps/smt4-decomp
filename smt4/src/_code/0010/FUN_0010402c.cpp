#include "gamedata/GameSaveBlocks.h"

/* The save body's own step, inlined into the wrapper: retail loads the save block again for the store and forms the
 * body's address (+0x88) first. */
static __inline void gameSaveBodyAddPlaySeconds(GameSaveBody *body, u32 amount)
{
    enum { MAX_PLAY_SECONDS = 9999 * 3600 + 59 * 60 + 59 };
    if (body->playSeconds + amount > MAX_PLAY_SECONDS) {
        body->playSeconds = MAX_PLAY_SECONDS;
    } else {
        body->playSeconds += amount;
    }
}

extern "C" {

/* Adds to the play time and caps it at 9999:59:59. */
void FUN_0010402c(u32 amount)
{
    gameSaveBodyAddPlaySeconds(&g_gameDataBlocks.saveBlock->body, amount);
}

} /* extern "C" */

#include "shard/W4_W4Match6b_GameDataBlock.h"

/* The save body's own step, inlined into the wrapper: retail loads the save block again for the capped store. */
static __inline void gameSaveBodyAddPoints(GameSaveBodyA *body, s32 amount)
{
    body->pointsTotal += amount;
    body->points += amount;
    body->points = body->points > 9999 ? 9999 : body->points;
}

/* Adds `amount` to the lifetime total and to the spendable points, capping them at 9999. */
extern "C" void gameDataAddCappedPoints(s32 amount)
{
    gameSaveBodyAddPoints(&g_gameDataBlocks.saveBlock->body, amount);
}

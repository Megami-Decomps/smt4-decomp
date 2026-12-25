#include "gamedata/GameSaveBlocks.h"

/* The save body's own step, inlined into the wrapper: retail loads the save block again for the store. */
static __inline void gameSaveBodyAddMoney(GameSaveBody *body, u32 amount)
{
    enum { MAX_MONEY = 9999999 };
    if (body->config.selection.state.money + amount > MAX_MONEY) {
        body->config.selection.state.money = MAX_MONEY;
    } else {
        body->config.selection.state.money += amount;
    }
}

/* Adds to the money, capped at 9,999,999. */
extern "C" void FUN_002f5004(u32 amount)
{
    gameSaveBodyAddMoney(&g_gameDataBlocks.saveBlock->body, amount);
}

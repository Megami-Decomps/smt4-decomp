#include "gamedata/GameSaveBlocks.h"

/* The save body's own step, inlined into the wrapper: retail loads the save block again for the store. */
static __inline void gameSaveBodyAddMoney(GameSaveBodyA *body, u32 amount)
{
    enum { MAX_MONEY = 9999999 };
    if (body->record.tail.unk08 + amount > MAX_MONEY) {
        body->record.tail.unk08 = MAX_MONEY;
    } else {
        body->record.tail.unk08 += amount;
    }
}

/* Adds to the money, capped at 9,999,999. */
extern "C" void gameDataAddMoneySaturating(u32 amount)
{
    gameSaveBodyAddMoney(&g_gameDataBlocks.saveBlock->body, amount);
}

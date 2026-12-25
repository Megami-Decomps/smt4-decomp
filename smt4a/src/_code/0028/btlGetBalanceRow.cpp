#include "battle/BtlDamage.h"

extern "C" {

extern BattleBalanceRowA DAT_0057a6ec[];

s32 gameDataBlocksGetTableFlag(void);

/* The row of the balance table for the current difficulty. */
BattleBalanceRowA *btlGetBalanceRow(void)
{
    s32 index;

    index = gameDataBlocksGetTableFlag();
    return &DAT_0057a6ec[index];
}

} /* extern "C" */

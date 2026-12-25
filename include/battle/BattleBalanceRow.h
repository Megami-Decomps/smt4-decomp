#ifndef BATTLE_BATTLEBALANCEROW_H
#define BATTLE_BATTLEBALANCEROW_H

#include "common.h"
#include <stddef.h>

/* One row (0x24 bytes) of the battle balance table: nine floats that tune damage scaling, hit
 * chances, the escape rate and amount scaling. Retail's rows for damage to enemies / to the party: 1.0 / 1.0,
 * 1.3 / 0.5 and 0.7 / 1.4. */
struct BattleBalanceRow {
    /* 0x00 */ f32 damageToEnemies;
    /* 0x04 */ f32 partyHitRate;     /* scales the hit chance of everyone but the enemies */
    /* 0x08 */ f32 damageToParty;
    /* 0x0C */ f32 partyAilmentRate; /* scales the chance of ailments on the party */
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 partySmirkRate;  /* scales the smirk chance of the party */
    /* 0x18 */ f32 enemySmirkRate;  /* and of the enemies */
    /* 0x1C */ f32 escapeRate;
    /* 0x20 */ f32 amountMultiplier;
};
typedef char BattleBalanceRowLayoutCheck[sizeof(BattleBalanceRow) == 0x24 &&
    offsetof(BattleBalanceRow, damageToParty) == 8 && offsetof(BattleBalanceRow, partySmirkRate) == 0x14 &&
    offsetof(BattleBalanceRow, escapeRate) == 0x1C && offsetof(BattleBalanceRow, amountMultiplier) == 0x20 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
/* The row of the battle balance table selected by the current difficulty. */
BattleBalanceRow *btlGetBalanceRow(void);
#ifdef __cplusplus
}
#endif

#endif

/* The flag masks the battle script commands of Apocalypse keep beside their own data (g_btlMessageFlagMasks), one
 * constant each: the same bits as IV's literals in BtlEntry.flags and BtlMainState.battleMask. */
#ifndef BATTLE_BATTLEMESSAGEMASKS_H
#define BATTLE_BATTLEMESSAGEMASKS_H
#include "common.h"
#include <stddef.h>

struct BattleMessageFlagMasks {
    /* 0x00 */ s32 moneyChange;     /* what the money banner counts to (scrComm_Message_SetMoneyChange) */
    /* 0x04 */ u8 unk04[4];
    /* 0x08 */ u64 entryPresent;    /* bit 0 */
    /* 0x10 */ u64 entryHero;       /* bit 1 */
    /* 0x18 */ u64 entryDemon;      /* bit 3 */
    /* 0x20 */ u64 entryEnemy;      /* bit 4 */
    /* 0x28 */ u64 entryDown;       /* bit 6 */
    /* 0x30 */ u64 entry16;         /* bit 16 */
    /* 0x38 */ u64 entryMarkOne;    /* bit 17 (scrComm_Battle_SetUnitMark) */
    /* 0x40 */ u64 entryMarkTwo;    /* bit 18 */
    /* 0x48 */ u64 enemyRemoved;    /* bit 16 of the battle's flags: a script took an enemy out */
};
typedef char BattleMessageFlagMasksOffsetsCheck[
    offsetof(BattleMessageFlagMasks, entryPresent) == 8 && offsetof(BattleMessageFlagMasks, entryDemon) == 0x18 &&
    offsetof(BattleMessageFlagMasks, entryDown) == 0x28 && sizeof(BattleMessageFlagMasks) == 0x50 ? 1 : -1];
#endif

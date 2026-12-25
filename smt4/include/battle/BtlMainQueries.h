#ifndef SMT4_BATTLE_BTLMAINQUERIES_H
#define SMT4_BATTLE_BTLMAINQUERIES_H

#include "common.h"

struct BtlEntry;
struct BtlMainState;

extern "C" {

/* The entry of the guest fighting beside the party, NULL when there is none. */
BtlEntry *btlMainFindActiveEntry(BtlMainState *battle);
/* Effects are skipped. */
s32 btlScriptUnitIsIncapacitated(BtlMainState *battle);

} /* extern "C" */

#endif

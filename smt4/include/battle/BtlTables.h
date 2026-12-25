/* The talk's tables, battle/talk/TalkBaseData.tbb, which the battle state keeps loaded. */
#ifndef SMT4_BATTLE_BTLTABLES_H
#define SMT4_BATTLE_BTLTABLES_H

#include "battle/Talk/TalkBaseData.h"
#include "battle/btlMain.h"

extern "C" {

/* One section of the file (TalkBaseSection), NULL when it is not loaded. */
void *btlGetTalkTable(BtlMainState *state, u32 section);

} /* extern "C" */

#endif

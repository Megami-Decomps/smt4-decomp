#ifndef SMT4_BATTLE_BTLTALKMODULE_H
#define SMT4_BATTLE_BTLTALKMODULE_H

/* battle/btlTalk.cpp's global and functions (Shin Megami Tensei IV). */

#include "battle/btlTalk.h"

extern "C" {

extern BtlTalk *g_btlTalk;                  /* NULL while no one talks */
extern const char *const g_btlTalkToneNames[]; /* a tone's suffix in the names of its files */

void btlTalkCreate(BtlMainState *battle, BtlUnit *unit, s32 mode, s32 enemyId);
void btlTalkDestroy(u32 job);
/* One frame of the talk; -1 once it is over. */
s32 btlTalkStep(BtlTalk *talk);
u32 btlTalkStartLoading(BtlTalk *talk);
/* Has the messages of `tone` loaded in the place of the current ones; 1 once they are in. */
s32 btlTalkLoadTone(BtlTalk *talk, s32 tone);
/* The tone's question table (BtlTalkQuestion), NULL while it is not loaded. */
void *btlTalkGetQuestions(BtlTalk *talk);
/* Makes the battle act on the talk's result. */
void btlTalkApplyResult(BtlMainState **reference, BtlUnit *unit);

} /* extern "C" */

#endif

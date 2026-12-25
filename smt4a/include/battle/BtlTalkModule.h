#ifndef SMT4A_BATTLE_BTLTALKMODULE_H
#define SMT4A_BATTLE_BTLTALKMODULE_H

/* battle/btlTalk.cpp's global and functions (Apocalypse). */

#include "battle/btlTalk.h"

/* The flag masks that follow the module's work pointer, the same bits as IV's literals. */
struct BtlTalkMasksA {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ u64 entryPresent;    /* bit 0 of an entry's flags */
    /* 0x10 */ u64 entryDown;       /* bit 6 */
    /* 0x18 */ u64 hidUi;        /* bit 29 of the battle's flags (BTL_STATE_TALK_HID_UI) */
};

extern "C" {

extern BtlTalkA *g_btlTalk;                 /* NULL while no one talks */
extern const char *g_btlTalkToneNames[116]; /* a tone's suffix in the names of its files */

void btlTalkStart(BtlMainStateA **reference, BtlUnitA *unit);
void btlTalkCreate(BtlMainStateA *battle, BtlUnitA *unit, s32 mode, s32 enemyId);
void btlTalkDestroy(u32 job);
/* One frame of the talk; -1 once it is over. */
s32 btlTalkStep(BtlTalkA *talk);
/* Has the messages of `tone` loaded in the place of the current ones; 1 once they are in. */
s32 btlTalkLoadTone(BtlTalkA *talk, s32 tone);
/* The tone's question table (BtlTalkQuestionA), NULL while it is not loaded. */
void *btlTalkGetQuestions(BtlTalkA *talk);
/* Makes the battle act on the talk's result. */
void btlTalkApplyResult(BtlMainStateA **reference, BtlUnitA *unit);

} /* extern "C" */

#define g_btlTalkMasks (*(const BtlTalkMasksA *)&g_btlTalk)

#endif

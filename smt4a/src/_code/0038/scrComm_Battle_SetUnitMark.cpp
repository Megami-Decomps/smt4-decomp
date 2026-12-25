#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlActionResolve.h"

namespace {
struct BattleMarkMasks {
    /* 0x00 */ u8 unk00[0x38];
    /* 0x38 */ u64 markOne;
    /* 0x40 */ u64 markTwo;
};
}

extern "C" {

extern BattleMarkMasks g_btlMessageFlagMasks;
s32 scrGetArg(s32 index);

/* Script command: give an entry mark 1 or 2 and record it in its slot store. */
u32 scrComm_Battle_SetUnitMark(void)
{
    u32 id = scrGetArg(0);
    s32 mark = scrGetArg(1);
    BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), id);

    if (entry != NULL) {
        switch (mark) {
        case 1:
            entry->flags |= g_btlMessageFlagMasks.markOne;
            btlSlotSetStoreValue(id, 0x1a, 1);
            break;
        case 2:
            entry->flags |= g_btlMessageFlagMasks.markTwo;
            btlSlotSetStoreValue(id, 0x1a, 2);
            break;
        }
    }
    return 1;
}

} /* extern "C" */

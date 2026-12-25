#include "gamedata/GameDataAccess_VariantG.h"

/* Whether the game flag of entry `index` in one of the two flag tables is set; entries without a flag (0) and unknown
 * tables are not. */
extern "C" bool FUN_00148bb8(u32 index, s32 table)
{
    const u16 firstFlags[14] = { 0, 0x484, 0x485, 0x486, 0x487, 0x488, 0x487, 0x487, 0, 0, 0, 0, 0x48b, 0 };
    const u16 secondFlags[14] = { 0, 0x484, 0x485, 0x486, 0x487, 0x487, 0x488, 0x489, 0x48a, 0, 0, 0, 0, 0x48b };
    u32 flag = 0;
    switch (table) {
    case 0:
        flag = firstFlags[index];
        break;
    case 1:
        flag = secondFlags[index];
        break;
    }
    if (flag != 0) {
        return gameFlagIsSet(flag);
    }
    return false;
}

#include "common.h"
#include "gamedata/SkillDataRecord.h"

struct EntryData {
    /* 0x00 */ u8 unk00[34];
    /* 0x22 */ u8 maximum;
};
extern "C" {
s32 skillSumRankBonuses(EntryData *entry, u32 index, s32 kind);
/* Returns the nonnegative amount remaining below the entry maximum. */
s32 FUN_003dfed4(u32 id, u32 index)
{
    EntryData *entry = (EntryData *)skillDataFindById(id);
    if (entry == NULL)
        return 0;
    s32 maximum = entry->maximum;
    s32 remaining = maximum - skillSumRankBonuses(entry, index, 4);
    if (remaining > 0)
        return remaining;
    return 1;
}
}

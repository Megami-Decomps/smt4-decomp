#include "battle/BtlMainAccess.h"
#include "shard/Shard004F.h"

extern "C" {

typedef struct HalfAt10Rec {
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ s16 unk10;
} HalfAt10Rec;

extern u32 btlScriptUnitHasFlags(void);
extern s32 btlGetMaxSlotMetric(u32 a);
extern HalfAt10Rec *btlEffectFindPreferredName(u32 a, u32 b);

s32 btlEffectGetDeathFrame(u32 a, u32 b)
{
    s32 result;
    HalfAt10Rec *rec;

    btlGetMainState();
    if (btlScriptUnitHasFlags() != 0) {
        result = 5;
    } else {
        rec = btlEffectFindPreferredName(a, b);
        result = 0;
        if (rec != NULL) {
            result = rec->unk10;
        }
        if (rec == NULL || result == 0) {
            return btlGetMaxSlotMetric(a);
        }
    }
    return result;
}

} /* extern "C" */

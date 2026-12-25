#include "battle/BtlMainAccess.h"
#include "common.h"

extern "C" {

/* Entry whose signed index sits at 400 (negative = invalid). */
typedef struct {
    u8 unk00[400];
    s16 index;          /* 0x190 */
} Entry;

typedef struct {
    u8 unk00[0x1f54];
    Entry *entry;       /* 0x1f54 */
} Owner;

int btlScriptUnitHasFlags(void);

/* The frame at which the damage number appears; while effects are skipped -1 with `strict`, else 0. */
int btlEffectGetNumberFrame(Owner *owner, int strict)
{
    if (owner->entry == NULL || owner->entry->index < 0) {
        return -1;
    }
    reinterpret_cast<int>(btlGetMainState());
    if (btlScriptUnitHasFlags() != 0) {
        return 0;
    }
    if (strict != 0) {
        reinterpret_cast<int>(btlGetMainState());
        if (btlScriptUnitHasFlags() != 0) {
            return -1;
        }
    }
    return owner->entry->index;
}

} /* extern "C" */

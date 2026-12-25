#include "battle/BtlMainAccess.h"

extern "C" {

/* Entry whose signed index sits at 400 (negative = invalid). */
typedef struct {
    u8 unk00[400];
    s16 index;          /* 0x190 */
} Entry;

typedef struct {
    u8 unk00[0x1cfc];
    Entry *entry;       /* 0x1cfc */
} Owner;

s32 btlScriptUnitIsIncapacitated(void); // declcheck: local (the shared declaration does not compile here or changes this unit)

/* The frame at which the damage number appears; while effects are skipped -1 with `strict`, else 0. */
s32 btlEffectGetNumberFrame(Owner *owner, s32 strict)
{
    if (owner->entry == NULL || owner->entry->index < 0) {
        return -1;
    }
    btlGetMainState();
    if (btlScriptUnitIsIncapacitated() != 0) {
        if (btlGetMainState()->editorMask & (2ULL << 32)) {
            return 0;
        }
    }
    if (strict != 0) {
        btlGetMainState();
        if (btlScriptUnitIsIncapacitated() != 0) {
            return -1;
        }
    }
    return owner->entry->index;
}

} /* extern "C" */

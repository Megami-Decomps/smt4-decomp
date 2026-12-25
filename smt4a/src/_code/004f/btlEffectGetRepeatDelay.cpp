#include "battle/BtlMainAccess.h"
#include "common.h"

extern "C" {

typedef struct SkillData {
    /* 0x000 */ u8 unk000[0x194];
    /* 0x194 */ s16 value;
} SkillData;

typedef struct BtlUnitRecord {
    /* 0x0000 */ u8 unk0000[0x1F54];
    /* 0x1F54 */ SkillData *skill;
} BtlUnitRecord;

extern int btlScriptUnitHasFlags(void *mainState);

/* The frames between the hits, or the targets, of an action; 0 without an effect or while effects are skipped. */
int btlEffectGetRepeatDelay(BtlUnitRecord *unit)
{
    if (unit->skill == NULL) {
        return 0;
    }
    if (btlScriptUnitHasFlags(static_cast<void *>(btlGetMainState())) != 0) {
        return 0;
    }
    return unit->skill->value;
}

} /* extern "C" */

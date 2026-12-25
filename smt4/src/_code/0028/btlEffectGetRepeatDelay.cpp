/* The frames between the hits, or the targets, of an action; 0 without an effect or while effects are skipped. */
#include "battle/BtlMainAccess.h"
#include "common.h"
#include "code/Code0028_Smt4.h"

extern "C" {

typedef struct Record {
    /* 0x000 */ u8 unk000[0x194];
    /* 0x194 */ s16 value;
} Record;

typedef struct Owner {
    /* 0x0000 */ u8 unk0000[0x1CFC];
    /* 0x1CFC */ Record *record;
} Owner;

extern s32 btlScriptUnitIsIncapacitated(void); // declcheck: local (the shared declaration does not compile here or changes this unit)

s32 btlEffectGetRepeatDelay(Owner *owner)
{
    s32 result = (s32)owner->record;

    if (result != 0) {
        btlGetMainState();
        result = btlScriptUnitIsIncapacitated();
        if (result == 0) {
            result = owner->record->value;
        } else {
            result = 0;
        }
    }
    return result;
}

}

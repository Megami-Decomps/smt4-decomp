#include "battle/BtlMainAccess.h"
#include "common.h"
#include <string.h>

extern "C" {

s32 btlEffectOwnerGetBestSlotValue(void *unit);
s32 btlScriptUnitIsIncapacitated(void); // declcheck: local (the shared declaration does not compile here or changes this unit)

typedef struct {
    u8 unk0[0x10];
    const char *name;  /* 0x10 */
} BtlEffectState;

extern BtlEffectState g_btlEffect;

typedef struct {
    char name[0x10];   /* 0x00 */
    s16 bonus;         /* 0x10 */
    u8 unk12[4];
} BtlNameBonus; /* size 0x16 */

typedef struct {
    u8 unk0[0xb0];
    BtlNameBonus entries[4]; /* 0xb0 */
} BtlNameBonusTable;

typedef struct {
    u8 unk0[0x1cfc];
    BtlNameBonusTable *bonusTable; /* 0x1cfc */
} BtlBonusUnit;

static BtlNameBonus *btlFindNameBonus(BtlBonusUnit *unit)
{
    s32 i;

    if (unit->bonusTable != NULL) {
        for (i = 0; i < 4; i++) {
            BtlNameBonus *entry = &unit->bonusTable->entries[i];
            if (entry->name != NULL && strcmp(entry->name, g_btlEffect.name) == 0) {
                return &unit->bonusTable->entries[i];
            }
        }
    }
    return NULL;
}

/* The frame of the effect's BADSTATUS timing entry, when an ailment shows; -1 without one. */
s32 btlEffectGetAilmentFrame(BtlBonusUnit *unit)
{
    BtlNameBonus *entry;
    s32 value;

    reinterpret_cast<s32>(btlGetMainState());
    if (btlScriptUnitIsIncapacitated() != 0) {
        return -1;
    }
    value = 0;
    entry = btlFindNameBonus(unit);
    if (entry != NULL) {
        value = btlEffectOwnerGetBestSlotValue(unit) + entry->bonus;
    }
    if (value == 0) {
        value = btlEffectOwnerGetBestSlotValue(unit);
    }
    return value;
}

} /* extern "C" */

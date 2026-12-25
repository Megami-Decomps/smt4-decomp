/* NON_MATCHING: only two register choices differ: retail puts the forced music kind 22 and the reloaded music kind
 * (compared with 9) in r1, the build in r0. */
#include "common.h"
#include "battle/BtlUnitTarget.h"
#include "gamedata/SkillDataLookup.h"
#include "gamedata/ConsumableRecord.h"

#define BTL_FLAG_SKIP_BGM_KIND 0x00000004ull
#define BTL_FLAG_FIXED_ENCOUNTER 0x00000040ull
#define BTL_FLAG_NO_MUSIC_CHANGE 0x00000100ull
#define BTL_ENTRY_BOSS_LOCK 0x08000000
#define BTL_ENTRY_FORCED_KIND 0x04000000

/* The unit data the entry points at: its kind and the id within that kind. */
struct BtlEntryUnit {
    /* 0x000 */ u8 unk000[0x14C];
    /* 0x14C */ s16 kind;
    /* 0x14E */ s16 id;
};

/* One song/slot record of the entry (id and a value). */
struct BtlEntrySlot {
    /* 0x0 */ s32 id;
    /* 0x4 */ s32 value;
};

/* The battle entry being set up (observed fields). */
struct BtlSetupEntry {
    /* 0x000 */ u8 unk000[0xC];
    /* 0x00C */ u32 unk00C;
    /* 0x010 */ u8 unk010[0xC];
    /* 0x01C */ u32 unk01C;
    /* 0x020 */ u8 unk020[8];
    /* 0x028 */ BtlEntryUnit *unit;
    /* 0x02C */ u8 unk02C[0x540];
    /* 0x56C */ u32 unk56C;
    /* 0x570 */ u32 unk570;
    /* 0x574 */ u32 unk574;
    /* 0x578 */ u8 unk578[0xC];
    /* 0x584 */ u32 unk584;
    /* 0x588 */ u32 unk588;
    /* 0x58C */ u32 unk58C;
    /* 0x590 */ u8 unk590[4];
    /* 0x594 */ u32 musicKind;
    /* 0x598 */ u8 unk598[4];
    /* 0x59C */ u8 unk59C;
    /* 0x59D */ u8 unk59D[0xB];
    /* 0x5A8 */ BtlEntrySlot slots[0x85];
};

/* The battle state (observed fields). */
struct BtlMainState {
    /* 0x0000 */ u8 unk0000[0x84];
    /* 0x0084 */ u32 unk84;
    /* 0x0088 */ u8 unk88[0x58];
    /* 0x00E0 */ u32 entryFlags;
    /* 0x00E4 */ u8 unk0E4[0x43BC];
    /* 0x44A0 */ u64 flags;
    /* 0x44A8 */ u8 unk44A8[0x534];
    /* 0x49DC */ u32 musicId;
};

/* The sound-effect record for the current table entry (observed fields). */
struct BtlSoundRecord {
    /* 0x00 */ u8 unk00[0x12];
    /* 0x12 */ u16 first;
    /* 0x14 */ u16 second;
};

/* A record of data table 40 (observed field). */
struct Table40Record {
    /* 0x00 */ u8 unk00[0x57];
    /* 0x57 */ u8 musicKind;
};

struct BtlMainFlags {
    /* 0x000 */ u8 unk000[0x634];
    /* 0x634 */ u32 flags;
};

extern "C" {

extern BtlMainFlags *g_btlMain;
extern u32 g_btlAux; // declcheck: local (the shared declaration does not compile here or changes this unit)

void FUN_002569ac(BtlMainState **battle, u32 value);
void entryInvalidateStateTable(BtlMainState *state);
void entryTableInvalidate(u32 table);
void FUN_003da890(u32 table);
void FUN_003d9d74(u32 table);
void FUN_003cee94(BtlMainState **battle, BtlSetupEntry *entry);
void runFourUpdates(u32 table);
s32 btlFindNthActiveSpecialEntry(BtlMainState *state, s32 flag);
BtlSoundRecord *btlEffectFindNamedEntry(u32 table, s32 flag); // declcheck: local (the shared declaration does not compile here or changes this unit)
void FUN_0023e52c(BtlMainState **battle, BtlSetupEntry *entry, u32 first, u32 second, s32 mode);
void FUN_003cc944(BtlMainState **battle, BtlSetupEntry *entry, s32 flag);
void modelSetResetSlots(u32 table);
void bgmSwitchCurrent(BtlMainState *state, u32 musicId);

/* Resets a battle entry, picks the music kind of its unit and starts the entry's audio. */
void btlEntrySetupMusic(BtlMainState **battle, BtlSetupEntry *entry, u32 unused3, u32 unused4)
{
    entry->unk570 = 0;
    entry->unk574 = 0;
    entry->unk00C = 0;
    entry->unk584 = 0;
    entry->unk588 = 0;
    entry->unk58C = 0;
    entry->unk56C = 0;
    entry->unk01C = 0;
    for (s32 i = 0; i < 0x85; i++) {
        entry->slots[i].id = -1;
        entry->slots[i].value = 0;
    }
    entry->unk59C = 0;
    FUN_002569ac(battle, (*battle)->unk84);
    btlEntryValuesCopy(battle, (BtlUnit *)entry);
    entry->musicKind = 0;
    if (((*battle)->flags & BTL_FLAG_SKIP_BGM_KIND) == 0) {
        if (((*battle)->flags & BTL_FLAG_FIXED_ENCOUNTER) == 0) {
            if (((*battle)->flags & BTL_FLAG_NO_MUSIC_CHANGE) == 0 && ((*battle)->entryFlags & BTL_ENTRY_BOSS_LOCK) == 0) {
                if (((*battle)->entryFlags & BTL_ENTRY_FORCED_KIND) != 0) {
                    entry->musicKind = 0x16;
                } else {
                    /* The skill whose table-40 record names the music: the devil's own id, or the item's skill. */
                    s32 id = 0;
                    if (entry->unit->kind == 2 || entry->unit->kind == 3) {
                        id = entry->unit->id;
                    } else if (entry->unit->kind == 8) {
                        ConsumableRecord *item = itemTableGetItemRecord(entry->unit->id);
                        if (item->skillId != 0) {
                            id = item->skillId;
                        }
                    }
                    if (id > 0) {
                        Table40Record *record = (Table40Record *)skillDataFindById(id);
                        u32 kind = 0;

                        if (record != NULL) {
                            kind = record->musicKind;
                        }
                        /* Kinds 0 and 1 leave the default music. */
                        if (record != NULL && kind != 1 && kind != 0) {
                            entry->musicKind = kind;
                        }
                    }
                }
            }
        }
    }
    entryInvalidateStateTable(*battle);
    entryTableInvalidate(g_btlAux);
    FUN_003da890(g_btlAux);
    if (entry->musicKind == 9) {
        FUN_003d9d74(g_btlAux);
    }
    FUN_003cee94(battle, entry);
    runFourUpdates(g_btlAux);
    {
        s32 preferFirst = 0;
        if (btlFindNthActiveSpecialEntry(*battle, 1) >= 0) {
            preferFirst = 1;
        }
        BtlSoundRecord *sound = btlEffectFindNamedEntry(g_btlAux, preferFirst);

        if (sound != NULL) {
            FUN_0023e52c(battle, entry, sound->first, sound->second, 0);
        } else {
            FUN_0023e52c(battle, entry, 0xFFFF, 0, 0);
        }
    }
    FUN_003cc944(battle, entry, 0);
    modelSetResetSlots(g_btlAux);
    g_btlMain->flags = (g_btlMain->flags & 0xFEFFFFFF) | 0x4000;
    switch (entry->unit->kind) {
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
    case 10:
    case 11:
        bgmSwitchCurrent(*battle, (*battle)->musicId);
        break;
    default:
        break;
    }
}

} /* extern "C" */

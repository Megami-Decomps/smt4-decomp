/* A demon's enemy record: one 0xA8-byte row of battle/NKMBaseTable.tbb table 1 (the game's data
 * table 0, section 1): level, HP, MP, stats, drops and AI script of the demon as an enemy. Found by id
 * with nkmEnemyFindById() (gamedata/NkmEnemyLookup.h of each game). IV's layout is NkmEnemyRecord,
 * Apocalypse's NkmEnemyRecordA; the demon's base record (table 0) is NkmBaseRecord. */
#ifndef GAMEDATA_NKMENEMYRECORD_H
#define GAMEDATA_NKMENEMYRECORD_H

#include "common.h"
#include <stddef.h>

/* One drop of a record: an item and its chance. */
struct Table00Choice {
    /* 0x00 */ u16 value;               /* the item */
    /* 0x02 */ u16 chance;
    /* 0x04 */ u16 unk04;
};

/* Apocalypse: a drop with this item is never what a demon offers in a talk. */
#define NKM_DROP_NOT_OFFERED 0x7B6

/* The flags negotiation reads. The code only says what the last two do; TALK_A to TALK_D go to the talk script as
 * they are (scrComm_Talk_GetEnemyFlagA to D). */
enum NkmEnemyFlag {
    NKM_ENEMY_TALK_A = 0x20,
    NKM_ENEMY_TALK_B = 0x40,
    NKM_ENEMY_TALK_C = 0x80,
    NKM_ENEMY_TALK_D = 0x100,
    NKM_ENEMY_STANDS_IN = 0x200,        /* may join in the place of another enemy of the battle */
    NKM_ENEMY_INTRODUCED = 0x400        /* may be sent by a demon the player has already */
};
/* The same in Apocalypse. */
enum NkmEnemyFlagA {
    NKM_ENEMY_A_NOT_RECRUITED = 0x02,   /* never offers to join when it is nearly beaten (battleTryRecruitEnemy) */
    NKM_ENEMY_A_TALK_A = 0x04,
    NKM_ENEMY_A_TALK_B = 0x08,
    NKM_ENEMY_A_TALK_C = 0x10,
    NKM_ENEMY_A_TALK_D = 0x20,
    NKM_ENEMY_A_STANDS_IN = 0x40,
    NKM_ENEMY_A_INTRODUCED = 0x80
};

/* IV's record. */
struct NkmEnemyRecord {
    /* 0x00 */ u16 id;
    /* 0x02 */ u8 level;
    /* 0x03 */ u8 levelFlags;           /* bit 0: preferred by sprite templates; bit 7: priority */
    /* 0x04 */ s32 maxHp;
    /* 0x08 */ s32 maxMp;
    /* 0x0C */ u16 stats[5];
    /* 0x16 */ u16 flags;              /* NkmEnemyFlag; bits 12 and up: the normal attack's targets */
    /* 0x18 */ u8 unk18[0xC];
    /* 0x24 */ u16 resistances[8];
    /* 0x34 */ u8 unk34[0x14];
    /* 0x48 */ u16 skills[8];
    /* 0x58 */ Table00Choice drops[3];
    /* 0x6A */ u16 unk6A;
    /* 0x6C */ u32 experience;
    /* 0x70 */ u32 price;               /* the compendium price */
    /* 0x74 */ s32 talkExperience;       /* what a talk that ends well pays */
    /* 0x78 */ u32 money;
    /* 0x7C */ u16 linkedIds[3];        /* demons whose registration also counts */
    /* 0x82 */ u16 introducedId;        /* the demon it sends in its place (scrComm_Talk_PickIntroducedDemon) */
    /* 0x84 */ u16 talkValueA;          /* read by the talk script alone, like the next */
    /* 0x86 */ u16 talkValueB;
    /* 0x88 */ s16 portraitId;          /* also the battle texture id */
    /* 0x8A */ char aiScriptName[6];     /* battle/AI/<name>.bf */
    /* 0x90 */ u8 unk90[0xE];
    /* 0x9E */ u8 arrangementFirst;     /* also the attack type */
    /* 0x9F */ u8 arrangementSecond;
    /* 0xA0 */ u16 selectionId;         /* also the help skill id */
    /* 0xA2 */ u8 bustUp;
    /* 0xA3 */ u8 unkA3;
    /* 0xA4 */ u8 variant;
    /* 0xA5 */ u8 scriptFlags;          /* read bit by bit by the script commands */
    /* 0xA6 */ u8 unkA6[2];
};

typedef char Table00RecordOffsetCheck[sizeof(NkmEnemyRecord) == 0xA8 &&
    offsetof(NkmEnemyRecord, level) == 2 && offsetof(NkmEnemyRecord, maxHp) == 4 &&
    offsetof(NkmEnemyRecord, stats) == 0xC && offsetof(NkmEnemyRecord, flags) == 0x16 &&
    offsetof(NkmEnemyRecord, resistances) == 0x24 && offsetof(NkmEnemyRecord, skills) == 0x48 &&
    offsetof(NkmEnemyRecord, drops) == 0x58 && offsetof(NkmEnemyRecord, experience) == 0x6C &&
    offsetof(NkmEnemyRecord, money) == 0x78 && offsetof(NkmEnemyRecord, linkedIds) == 0x7C &&
    offsetof(NkmEnemyRecord, portraitId) == 0x88 && offsetof(NkmEnemyRecord, aiScriptName) == 0x8A &&
    offsetof(NkmEnemyRecord, arrangementFirst) == 0x9E && offsetof(NkmEnemyRecord, selectionId) == 0xA0 &&
    offsetof(NkmEnemyRecord, variant) == 0xA4 ? 1 : -1];

/* Apocalypse's record. */
struct NkmEnemyRecordA {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 level;               /* bit 15 is a flag */
    /* 0x04 */ s32 maxHp;
    /* 0x08 */ s32 maxMp;
    /* 0x0C */ u16 stats[5];            /* the thresholds scripts compare the player's stats with */
    /* 0x16 */ u16 flags;               /* NkmEnemyFlagA; bit 2: the target panel hides the demon until it is registered */
    /* 0x18 */ u8 unk18[0xC];
    union {
        /* 0x24 */ u16 resistances[8];  /* bits 10 and up hold the kind shown on the target panel */
        /* 0x24 */ u16 affinities[22];  /* the same entries with the ailments' (11-19); low 10 bits: the rate */
    };
    /* 0x50 */ u16 skills[8];
    /* 0x60 */ Table00Choice choices[3];
    /* 0x72 */ u8 unk72[2];
    /* 0x74 */ u32 experience;          /* a talk that ends well pays a quarter of it */
    /* 0x78 */ u8 unk78[4];
    /* 0x7C */ u32 money;
    /* 0x80 */ u16 relatedIds[3];
    /* 0x86 */ u16 introducedId;        /* the demon it sends in its place (scrComm_Talk_PickIntroducedDemon) */
    /* 0x88 */ u16 talkValueA;          /* read by the talk script alone, like the next */
    /* 0x8A */ u16 talkValueB;
    /* 0x8C */ s16 battleTextureId;
    /* 0x8E */ char aiScriptName[6];     /* battle/AI/<name>.bf */
    /* 0x94 */ u8 unk94[0xE];
    /* 0xA2 */ u8 bustUp;               /* the bust-up height: 0 tall, 1 average, 2 low */
    /* 0xA3 */ u8 bustUpVariation;
    /* 0xA4 */ u8 variant;              /* the texture variant drawn for the demon */
    /* 0xA5 */ u8 scriptFlags;          /* read bit by bit by the script commands; bits 2-7: the talk bust-up category */
    /* 0xA6 */ u8 unkA6[2];
};

typedef char Table00RecordAOffsetCheck[sizeof(NkmEnemyRecordA) == 0xA8 &&
    offsetof(NkmEnemyRecordA, level) == 2 && offsetof(NkmEnemyRecordA, maxHp) == 4 &&
    offsetof(NkmEnemyRecordA, stats) == 0xC && offsetof(NkmEnemyRecordA, flags) == 0x16 &&
    offsetof(NkmEnemyRecordA, resistances) == 0x24 &&
    offsetof(NkmEnemyRecordA, skills) == 0x50 && offsetof(NkmEnemyRecordA, choices) == 0x60 &&
    offsetof(NkmEnemyRecordA, experience) == 0x74 && offsetof(NkmEnemyRecordA, relatedIds) == 0x80 &&
    offsetof(NkmEnemyRecordA, talkValueA) == 0x88 && offsetof(NkmEnemyRecordA, battleTextureId) == 0x8C && offsetof(NkmEnemyRecordA, aiScriptName) == 0x8E &&
    offsetof(NkmEnemyRecordA, bustUp) == 0xA2 && offsetof(NkmEnemyRecordA, variant) == 0xA4 && offsetof(NkmEnemyRecordA, scriptFlags) == 0xA5 ? 1 : -1];

#endif

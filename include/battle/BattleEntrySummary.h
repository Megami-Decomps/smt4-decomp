#ifndef BATTLE_BATTLEENTRYSUMMARY_H
#define BATTLE_BATTLEENTRYSUMMARY_H
#include "common.h"
#include <stddef.h>

/* What btlEntryBuildSummary reports about the action a battle entry is about to take: the attack
 * data of its weapon, demon record, skill or item (0x22 bytes, halfword aligned). */
struct BattleEntrySummary {
    /* 0x00 */ u16 targeting;      /* 1, 3, 6: scope 1; 5: scope 2 */
    /* 0x02 */ u16 element;         /* 0: physical, 1: gun, then as BtlUnitData.values */
    /* 0x04 */ s16 category;       /* a skill's category; 3 for a plain item, 0 for a normal attack */
    /* 0x06 */ u16 accuracy;       /* percent: scales the hit chance */
    /* 0x08 */ u16 powerPercent;   /* scales the damage: 100 but for a demon, whose record sets it */
    /* 0x0A */ u16 power;          /* a gun's and its bullet's are added */
    /* 0x0C */ u16 criticalRate;   /* percent: the critical chance before luck */
    /* 0x0E */ u8 targetTypePercent[3]; /* scales the damage by the target's targetType; 0: unchanged */
    /* 0x11 */ u8 ailment;
    /* 0x12 */ u8 ailmentRate;
    /* 0x13 */ u8 ailmentGroup;
    /* 0x14 */ u8 dazeRate;        /* Apocalypse: chance of ailment kind 12 on top of `ailment`, 0: none */
    /* 0x15 */ u8 unk15;
    /* 0x16 */ s16 skillId;        /* -1 for the actions that use none */
    /* 0x18 */ u16 equipmentId;
    /* 0x1A */ s16 itemId;
    /* 0x1C */ u8 scope;           /* 0: one target, 1: everyone, else: all present */
    /* 0x1D */ u8 hpDrainPercent;  /* share of the damage the user gets back as HP; the damage is a third then, 100 at most */
    /* 0x1E */ u8 mpDrainPercent;  /* the same for MP; an action with only one of the two leaves the other alone */
    /* 0x1F */ u8 minimumHits;
    /* 0x20 */ u8 maximumHits;
    /* 0x21 */ u8 unk21;
};
typedef char BattleEntrySummaryLayoutCheck[
    sizeof(BattleEntrySummary) == 0x22 && offsetof(BattleEntrySummary, skillId) == 0x16 &&
    offsetof(BattleEntrySummary, power) == 0x0A && offsetof(BattleEntrySummary, ailment) == 0x11 &&
    offsetof(BattleEntrySummary, equipmentId) == 0x18 && offsetof(BattleEntrySummary, scope) == 0x1C ? 1 : -1];
typedef char BattleEntrySummaryRatioOffsets[
    offsetof(BattleEntrySummary, hpDrainPercent) == 0x1D &&
    offsetof(BattleEntrySummary, mpDrainPercent) == 0x1E &&
    offsetof(BattleEntrySummary, maximumHits) == 0x20 ? 1 : -1];

/* Apocalypse's summary (0x34 bytes): the same fields, then some of its own. */
struct BattleEntrySummaryA {
    /* 0x00 */ BattleEntrySummary base;
    /* 0x22 */ u8 unk22[2];
    /* 0x24 */ s32 unk24;          /* 1: 1.5 times, 2: 5 times the damage while the target's motionState is set; nonzero: btlGetAffinity replaces the target's affinity flags with 0x800000 */
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 needsSmirk;       /* nonzero: its stat changes need a smirk or a demon with a good affinity */
    /* 0x2A */ u8 unk2A[2];
    /* 0x2C */ u8 smirkEffect;     /* nonzero: stronger while the user has BTL_STATUS_SMIRK */
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u16 powerPerAilment; /* added to the power for each ailment of the target */
    /* 0x30 */ u16 ailmentPercent; /* scales the damage to a target with an ailment; 0: unchanged */
    /* 0x32 */ u8 usesLevel;       /* nonzero: damage from the user's level alone, not the stats */
    /* 0x33 */ u8 notAnswered;      /* nonzero: no counter answers it */
};
typedef char BattleEntrySummaryASizeCheck[sizeof(BattleEntrySummaryA) == 0x34 &&
    offsetof(BattleEntrySummaryA, smirkEffect) == 0x2C && offsetof(BattleEntrySummaryA, powerPerAilment) == 0x2E &&
    offsetof(BattleEntrySummaryA, usesLevel) == 0x32 ? 1 : -1];
#endif

/* battle/btlUnit.c: the battle unit, the work block of one acting combatant, and the action module's
 * slots that hold the units (g_btlAction.slots). btlUnitGet (battle/BattleUnitSlot.h, per game) returns
 * the unit a script context selects. */
#ifndef BATTLE_BTLUNITWORK_H
#define BATTLE_BTLUNITWORK_H

#include "common.h"
#include <stddef.h>

struct BtlEntry;
struct BtlUnitData;
struct BtlCombatantEntryA;
struct BtlUnitDataA;
struct BtlActionRecord;
struct BattleRosterRecordA;

/* Halfword index of the per-slot table in a unit's data block (BtlUnitDataA.values). */
#define BTL_UNIT_SLOT_TABLE 0xA9
/* The same table in Shin Megami Tensei IV (BtlUnitData.values). */
#define BTL_UNIT_SLOT_TABLE_IV 0x93

/* One result a unit notes for a target (0x5A8 / 0x5B8): the listed id and a BtlTargetResult; entry -1 and value
 * 0 mark a free pair. */
typedef struct BtlUnitTargetPair {
    /* 0x0 */ s32 entry;
    /* 0x4 */ s32 value;
} BtlUnitTargetPair;

#define BTL_UNIT_TARGET_PAIR_COUNT 133

/* What an IV unit tracks for one target while its action plays out. */
struct BtlUnitTargetState {
    /* 0x00 */ u16 startFrame;     /* the target's animation window (frameRangeExtend) */
    /* 0x02 */ u16 endFrame;
    /* 0x04 */ u16 hp;             /* the HP the target is left with as the queued hits land (btlUnitChangeTargetHp) */
    /* 0x06 */ u16 maxHp;
    /* 0x08 */ u8 unk08[2];
};

enum { BTL_UNIT_TARGET_COUNT = 109 };

/* A battle unit (Shin Megami Tensei IV): the work block of one acting combatant. The action module
 * keeps four of them (g_btlAction.slots); btlUnitGet returns the one a script context selects. */
typedef struct BtlUnit {
    /* 0x000 */ u32 flags;
    /* 0x004 */ s8 state;           /* 5: down */
    /* 0x005 */ u8 command;         /* the action command requested next */
    /* 0x006 */ u16 frames;
    /* 0x008 */ u32 timer;
    /* 0x00C */ u8 unk00C[4];
    /* 0x010 */ s32 turnResult;     /* the worst BtlTurnResult among the action's targets */
    /* 0x014 */ u8 unk014[4];
    /* 0x018 */ s32 extraTurns;     /* the BtlTurnResult of the skill's own press turns, paid after turnResult */
    /* 0x01C */ s32 lastFrame;      /* the last frame at which the queued action still shows something */
    /* 0x020 */ BtlEntry *entry;    /* the unit's battle entry */
    /* 0x024 */ BtlActionRecord *record;
    /* 0x028 */ BtlUnitData *data;  /* the entry's data block (btlFindEntryBlockByMemberId) */
    /* 0x02C */ s16 index;
    /* 0x02E */ u8 unk02E[2];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 argument;
    /* 0x038 */ s8 targets[0x6D]; /* indexed by battle entry: 1 = selected as a target */
    /* 0x0A5 */ u8 unk0A5[0x4DB];
    /* 0x580 */ s32 parameter;      /* mode 4: the passive skill the action comes from */
    /* 0x584 */ s32 unk584;
    /* 0x588 */ s32 hpDealt;        /* the damage of the whole action */
    /* 0x58C */ s32 mpDealt;
    /* 0x590 */ u8 unk590[4];
    /* 0x594 */ u32 effectKind;     /* the kind of its effect models (BtlEffectWork.effectKind) */
    /* 0x598 */ s32 delaysTargets;  /* 1: each target reacts at its own delay (BtlActionRecord.pendingValue) */
    /* 0x59C */ u8 enemyFell;       /* the action defeated an enemy */
    /* 0x59D */ u8 unk59D[0xB];
    /* 0x5A8 */ BtlUnitTargetPair pairs[BTL_UNIT_TARGET_PAIR_COUNT];
    /* 0x9D0 */ BtlUnitTargetState targetStates[BTL_UNIT_TARGET_COUNT]; /* indexed by a target's listed id */
    /* 0xE12 */ u8 unkE12[0x106];
} BtlUnit;

/* One of the action module's unit slots: the script context that owns it, then the unit. */
typedef struct BtlActionSlot {
    /* 0x000 */ void *owner;
    /* 0x004 */ BtlUnit unit;
} BtlActionSlot;

typedef char BtlUnitLayoutCheck[
    sizeof(BtlUnit) == 0xF18 && sizeof(BtlActionSlot) == 0xF1C && offsetof(BtlActionSlot, unit) == 4 &&
    offsetof(BtlUnit, state) == 4 && offsetof(BtlUnit, command) == 5 && offsetof(BtlUnit, entry) == 0x20 &&
    offsetof(BtlUnit, data) == 0x28 && offsetof(BtlUnit, targets) == 0x38 &&
    offsetof(BtlUnit, parameter) == 0x580 && offsetof(BtlUnit, effectKind) == 0x594 &&
    offsetof(BtlUnit, pairs) == 0x5A8 && offsetof(BtlUnit, targetStates) == 0x9D0 &&
    sizeof(BtlUnitTargetState) == 0xA ? 1 : -1];

/* What an Apocalypse unit tracks for one target while its action plays out (0x10 bytes). */
typedef struct BtlUnitTargetStateA {
    /* 0x0 */ u16 startFrame;       /* the target's animation window (btlCommandExtendAnimationWindow) */
    /* 0x2 */ u16 endFrame;
    /* 0x4 */ s32 hp;               /* the HP the target is left with as the queued hits land (btlUnitChangeTargetHp) */
    /* 0x8 */ s32 recoveryPercent;  /* what a tier-2 survival restores; an action starts with the maximum HP here */
    /* 0xC */ u8 unk0C[4];
} BtlUnitTargetStateA;

#define BTL_UNIT_TARGET_STATE_COUNT 133

/* The same unit in Apocalypse; the action module keeps twelve of them. */
typedef struct BtlUnitA {
    /* 0x000 */ u32 flags;
    /* 0x004 */ s8 state;
    /* 0x005 */ u8 command;         /* the action command requested next */
    /* 0x006 */ u16 ticks;          /* increments while the current action state runs */
    /* 0x008 */ u32 elapsed;        /* reset together with ticks when the command changes */
    /* 0x00C */ u32 unk00C;         /* cleared when an action starts (btlUnitStartAction) */
    /* 0x010 */ s32 turnResult;     /* the worst BtlTurnResult among the action's targets */
    /* 0x014 */ u8 unk014[4];
    /* 0x018 */ s32 extraTurns;     /* the BtlTurnResult of the skill's own press turns, paid after turnResult */
    /* 0x01C */ s32 lastFrame;      /* the last frame at which the queued action still shows something */
    /* 0x020 */ BtlCombatantEntryA *entry; /* the unit's battle entry */
    /* 0x024 */ BattleRosterRecordA *record; /* the roster record of the action's current target */
    /* 0x028 */ BtlUnitDataA *data;  /* the entry's data block (btlFindEntryBlockByMemberId) */
    /* 0x02C */ u16 id;
    /* 0x02E */ u8 unk02E[2];
    /* 0x030 */ s32 mode;           /* 0: an action of its own, 4: a counter, 5: repeats the damage its entry took */
    /* 0x034 */ u8 unk034[4];
    /* 0x038 */ s8 targets[0x85]; /* indexed by battle entry: 1 = selected as a target */
    /* 0x0BD */ u8 unk0BD[0x4AF];
    /* 0x56C */ u32 unk56C;         /* 0x56C-0x574 and 0x584-0x58C: cleared when an action starts (btlUnitStartAction) */
    /* 0x570 */ u32 unk570;
    /* 0x574 */ u32 unk574;
    /* 0x578 */ u8 unk578[8];
    /* 0x580 */ s32 parameter;      /* mode 4: the passive skill that counters */
    /* 0x584 */ u32 unk584;
    /* 0x588 */ s32 hpDealt;        /* the damage of the whole action */
    /* 0x58C */ s32 mpDealt;
    /* 0x590 */ u8 unk590[4];
    /* 0x594 */ u32 cameraMode;     /* the action's camera mode (FUN_004e69e8) */
    /* 0x598 */ s32 delaysTargets;  /* 1: each target reacts at its own delay (BattleRosterRecordA.action.delay) */
    /* 0x59C */ u8 enemyFell;       /* the action defeated an enemy */
    /* 0x59D */ s8 uiMode;          /* the command menu variant (dispatchBattleCommandUiVariant) */
    /* 0x59E */ u8 unk59E[2];
    /* 0x5A0 */ u32 targetRule;     /* the rule and argument the AI script last chose the target by (enum BtlTargetRule) */
    /* 0x5A4 */ u32 targetRuleArgument;
    /* 0x5A8 */ s32 menuArgument;   /* the argument of the command menu's kind-7 choice (btlUnitStepCommandMenu) */
    /* 0x5AC */ u8 unk5AC[0xC];
    /* 0x5B8 */ BtlUnitTargetPair pairs[BTL_UNIT_TARGET_PAIR_COUNT];
    /* 0x9E0 */ BtlUnitTargetStateA targetStates[BTL_UNIT_TARGET_STATE_COUNT]; /* indexed by a target's listed id */
    /* 0x1230 */ u8 unk1230[0x14];
    /* 0x1244 */ s16 motion;       /* the motion its entry plays for the action (btlMotionFindSequence) */
    /* 0x1246 */ u8 unk1246[0xA];
} BtlUnitA;

typedef struct BtlActionSlotA {
    /* 0x000 */ void *owner;
    /* 0x004 */ BtlUnitA unit;
#ifdef __cplusplus
    /* Requests the unit's next action command. */
    void setCommand(u8 command) { unit.command = command; }
#endif
} BtlActionSlotA;

typedef char BtlUnitALayoutCheck[
    sizeof(BtlUnitA) == 0x1250 && sizeof(BtlActionSlotA) == 0x1254 && offsetof(BtlUnitA, entry) == 0x20 &&
    offsetof(BtlUnitA, ticks) == 0x06 && offsetof(BtlUnitA, elapsed) == 0x08 &&
    offsetof(BtlUnitA, data) == 0x28 && offsetof(BtlUnitA, targets) == 0x38 &&
    offsetof(BtlUnitA, cameraMode) == 0x594 && offsetof(BtlUnitA, uiMode) == 0x59D && offsetof(BtlUnitA, targetRule) == 0x5A0 && offsetof(BtlUnitA, pairs) == 0x5B8 &&
    offsetof(BtlUnitA, record) == 0x24 && offsetof(BtlUnitA, lastFrame) == 0x1C &&
    offsetof(BtlUnitA, unk56C) == 0x56C &&
    offsetof(BtlUnitA, unk584) == 0x584 && offsetof(BtlUnitA, parameter) == 0x580 &&
    offsetof(BtlUnitA, motion) == 0x1244 && offsetof(BtlUnitA, enemyFell) == 0x59C &&
    offsetof(BtlUnitA, targetStates) == 0x9E0 && sizeof(BtlUnitTargetStateA) == 0x10 ? 1 : -1];

#endif

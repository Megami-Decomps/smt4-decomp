/* battle/btlMain.c: the battle system's central state. Only the fields the readable code touches
 * are named so far. */
#ifndef BATTLE_BTLMAIN_H
#define BATTLE_BTLMAIN_H

#include "common.h"
#include "battle/BattleRosterCache.h"
#include "shard/W6_W6Match1_BattleCountSlot.h"
#include "battle/btlCamera.h"
#include "battle/btlStage.h"
#include <stddef.h>


struct ScriptProcess;
struct BtlActionRecord;
struct BtlEntry;
struct BattleActionHistoryEntry;

struct BtlEncounterEntry {
    s32 id;
    s16 listedId;
    s8 category;
    u8 unk07[0x19];
};
typedef char BtlEncounterEntrySizeCheck[sizeof(BtlEncounterEntry) == 0x20 ? 1 : -1];

/* One unit's status record in the battle state's table (BtlMainState.unitStatus). */
typedef struct BtlScriptStatusRecord {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 unitId;
    /* 0x06 */ u8 statusA;
    /* 0x07 */ u8 statusB;
} BtlScriptStatusRecord;
typedef char BtlScriptStatusRecordLayout[
    sizeof(BtlScriptStatusRecord) == 8 &&
    offsetof(BtlScriptStatusRecord, statusA) == 6 &&
    offsetof(BtlScriptStatusRecord, statusB) == 7 ? 1 : -1];

/* Apocalypse: the same for a unit its flags name. */
struct BtlScriptStatusRecordA {
    /* 0x0 */ u32 flags;
    /* 0x4 */ u16 unitId;
    /* 0x6 */ u8 statusA;
    /* 0x7 */ u8 statusB;
    /* 0x8 */ u8 turnStatus;     /* cleared when the unit's side starts its turn */
    /* 0x9 */ u8 unk9[3];
};

struct BtlLoadedActionResource {
    u32 unk00;
    s32 id; /* 0x04 */
};

/* A pending resource load of the battle's action effects. */
struct BtlActionLoadSlot {
    /* 0x00 */ u32 flags;   /* 1: header parsed, 2: textures loaded */
    /* 0x04 */ s32 id;      /* the resource's id, -1 when free */
};

/* A four-word command listed for the turn (both games: IV listedActions, Apocalypse commands). */
struct BtlPendingCommand {
    /* 0x00 */ u32 kind;
    /* 0x04 */ s32 unitIndex;
    /* 0x08 */ u32 first;
    /* 0x0C */ u32 second;
};
typedef char BtlPendingCommandLayoutCheck[sizeof(BtlPendingCommand) == 0x10 &&
    offsetof(BtlPendingCommand, unitIndex) == 4 && offsetof(BtlPendingCommand, first) == 8 &&
    offsetof(BtlPendingCommand, second) == 0xC ? 1 : -1];

/* The battle's state block, kept by a module global (Shin Megami Tensei IV layout). Its allocation is
 * 0x4A58 bytes (FUN_001b0db4 allocates it with the size of this block). */
typedef struct BtlMainState {
    union {
        /* 0x0000 */ u8 unk0000[0x1E84];
        /* 0x0000 */ u32 job;         /* job that runs the battle */
        struct {
            u8 prefix[0x1C];
            /* 0x001C */ u32 job;
        } targetSelect;
        struct {
            u8 prefix[0x20];
            /* 0x0020 */ u32 job;     /* the task of a negotiation (battle/btlTalk.h) */
        } talkTask;
        struct {
            u8 prefix[0x2C];
            /* 0x002C */ u32 jobB;        /* second job */
            /* 0x0030 */ u8 unk0030[0x30];
            /* 0x0060 */ u8 freeOnEnd;    /* 0 = keep the block after the job ends */
            /* 0x0061 */ u8 unk0061[3];
            /* 0x0064 */ u32 mode;
            /* 0x0068 */ s32 nextState;   /* the state the battle's main process enters next */
            /* 0x006C */ u8 unk006C[0x14];
            /* 0x0080 */ s8 firstBonus;
            /* 0x0081 */ s8 secondBonus;
            /* 0x0082 */ u8 unk0082[6];
            /* 0x0088 */ s32 result;      /* the battle's outcome (the main process tests 2, 3 and 4) */
            /* 0x008C */ u8 unk008C[0x38];
            /* 0x00C4 */ s32 selectionIndex;
            /* 0x00C8 */ u8 unk00C8[0x90];
            /* 0x0158 */ u32 selectedIds[1];
        } core;
        struct {
            u8 prefix[0x16C];
            /* 0x016C */ s32 waitCount;   /* positive while the turn's end has to wait (the main process holds state 8) */
        } turnEnd;
        struct {
            u8 prefix[0x58];
            /* 0x58 */ u32 job;
        } editor;
        struct {
            u8 prefix[0x5C];
            /* 0x5C */ u32 job;       /* the job the debug flag menu's list is created under */
        } flagMenu;
        struct {
            u8 prefix[0x30];
            /* 0x0030 */ u32 job;
            u8 unk34[0x94];
            /* 0x00C8 */ u8 description[0x1F];
            /* 0x00E7 */ s8 defaultStage;
            /* 0x00E8 */ s8 defaultVariant;
            u8 unkE9[0x53];
            /* 0x013C */ BtlStageIdPair identifiers;
        } stageSetup;
        struct {
            u8 unk000BeforeSprite[0xC0];
            /* 0x0C0 */ s32 templateIndex;
            /* 0x0C4 */ s32 fallbackIndex;
            u8 unk0C8[0x7C];
            /* 0x144 */ void *metadata;
            /* 0x148 */ s32 metadataIndex;
            u32 unk14C;
            /* 0x150 */ s32 bank;
            /* 0x154 */ s32 page;
            /* 0x158 */ u32 coordinates[5];
        } spriteSource;
        struct {
            u8 prefix[0xf4];
            /* 0x00f4 */ u8 kind;           /* an ailment kind the battle favours, 0 for none */
            u8 unused;
            /* 0x00f6 */ s8 bonus;          /* added to its chance (btlRollAilments) */
        } favouredAilment;
        struct {
            u8 unk0000[8];
            /* 0x008 */ u32 drawJob;
            u8 unk0c[0xb4];
            /* 0x0C0 */ s32 encounterId;
            u8 unkc4[0x1c];
            /* 0x0E0 */ u32 flags;
            /* 0x0E4 */ u32 flagsE4;
            u8 unke8[0x30C];
            /* 0x3F4 */ BtlEncounterEntry records[50];
        } encounter;
        struct {
            u8 unk0000[0x7C];
            /* 0x7C */ u32 flags;  /* bit 0 picks action kind 10 over 11 */
            u8 unk80[4];
            /* 0x84 */ s32 index;
            /* 0x88 */ s32 mode;
        } actionState;
        struct {
            u8 prefix[0xF2];
            /* 0x00F2 */ u16 devilId;
        } devil;
        struct {
            u8 prefix[0x8C];
            /* 0x008C */ u16 ids[20];
            /* 0x00B4 */ s16 count;
        } slotSkills;
        struct {
            u8 prefix[0xB8];
            /* 0x00B8 */ s32 kind;     /* what ends the battle with result 13 when an enemy falls: 1 any blow that was
                                        * not repelled, 2 a blow without ailments */
        } winCondition;
        struct {
            u8 prefix[0xB8];
            /* 0x00B8 */ u32 mapId;
            /* 0x00BC */ u32 spawnId;
        } scenarioLocation;       /* the map start restored from battle/Systematic.tbb */
    };
    /* 0x1E84 */ s16 unitTotal;
    /* 0x1E86 */ u8 unk1E86[2];
    struct {
        /* 0x1E88 */ void *file;
        /* 0x1E8C */ u8 unk1E8C[0xC];
    } arrangement;
    /* 0x1E98 */ struct BtlActionRecord *actions;
    /* 0x1E9C */ u8 groupCount;
    /* 0x1E9D */ u8 completedCount;
    /* 0x1E9E */ u8 unk1E9E[0x11E];
    /* 0x1FBC */ struct BattleActionHistoryEntry *history;
    /* 0x1FC0 */ struct BtlEntry *entries;        /* BTL_ENTRY_COUNT entries */
    union {
        /* 0x1FC4 */ u8 unk1fc4[0xC];
        struct {
            /* 0x1FC4 */ s16 party;    /* the party's active entries, the guest not counted */
            /* 0x1FC6 */ s16 enemies;  /* the active enemy entries */
        } activeCount;
        struct {
            u8 unk1FC4[4];
            /* 0x1FC8 */ s16 kind;     /* the entry whose turn it is (battleInitializeTurnOrder sets it) */
            /* 0x1FCA */ s16 second;
        } resolution;
    };
    /* 0x1FD0 */ s64 pendingAction;
    union {
        /* 0x1FD8 */ u8 unk1fd8[0x44A0 - 0x1FD8];
        /* 0x1FD8 */ s64 secondaryPendingAction;
        struct {
            u8 unk1FD8[0x15C];
            /* 0x2134 */ BtlLoadedActionResource *resources[42];
            /* 0x21DC */ s16 retainedIds[42];
            u8 unk2230[0x2224];
            /* 0x4454 */ s32 selectedAction;
            /* 0x4458 */ BtlLoadedActionResource *selectedResource;
        } actionCleanup;
        /* The summon effect's load (btlSummonLoadAndSpawn): the same block as actionCleanup, with the load
         * slots before the resources and the load's step. */
        struct {
            u8 unk1FD8[0xC];
            /* 0x1FE4 */ BtlActionLoadSlot slots[42]; /* slots[0] tracks the summon's resource */
            /* 0x2134 */ BtlLoadedActionResource *resources[42];
            u8 unk21DC[0x2274];
            /* 0x4450 */ u8 step;              /* 0: find or request the resource, 1: wait for it and spawn */
            /* 0x4451 */ u8 unk4451[3];
            /* 0x4454 */ s32 selectedAction;   /* the action record spawned, -1 while none */
            /* 0x4458 */ BtlLoadedActionResource *selectedResource;
        } actionLoad;
        struct {
            u8 prefix1FD8[0x258];
            void *commonMessages;
            void *talkSystemMessages;
            void *talkBaseData;      /* battle/talk/TalkBaseData.tbb (battle/Talk/TalkBaseData.h) */
            void *systematicTable;
            void *subQuestGuestMessages;
            void *bossDeadTable;
            void *legionMessages;
            void *legionMessageTable;
            void *legionScript;
            ScriptProcess *process;
        } residentResources;
        struct {
            u8 prefix1FD8[0x258];
            /* 0x2230 */ u32 messageHandle;    /* the unit/message the battle's pending request is aimed at */
            /* 0x2234 */ u32 messageWindow;    /* the window the battle's choice is shown in */
        } dialog;
        struct {
            u8 unk1FD8[0x282];
            /* 0x225A */ s16 enemyId;           /* listed id of the enemy the talk is held with */
            /* 0x225C */ s32 outcome;           /* how it ended (battle/btlTalk.h): BtlTalkOutcome, */
            /* 0x2260 */ u32 event;             /* BtlTalkEvent */
            /* 0x2264 */ s32 target;            /* and BtlTalkTarget */
            /* 0x2268 */ u32 unk2268;
            /* 0x226C */ s32 highestLevel;      /* of the enemies talked to in this battle */
        } talkResult;
        struct {
            u8 unk1FD8[0x338];
            /* 0x2310 */ BtlPendingCommand *actions; /* the actions listed for the turn (btlHasFilteredCommand) */
            /* 0x2314 */ s32 count;
        } listedActions;
        struct {
            u8 unk1FD8[0x290];
            /* 0x2268 */ u32 command;           /* the battle debug menu's command value */
        } debugMenu;
        struct {
            u8 unk1FD8[0xF2E];
            /* 0x2F06 */ s16 order[12];    /* entry index of each turn, -1 = empty */
            /* 0x2F1E */ s16 cursor;       /* the current turn, -1 = none */
        } turnOrder;
        struct {
            u8 prefix1FD8[0xF5C];
            /* 0x2F34 */ s32 count;
        } slotSelection;
        struct {
            u8 prefix1FD8[0xF54];
            /* 0x2F2C */ s32 lastSaveTime;   /* "last save time" */
            /* 0x2F30 */ u32 unk2F30;
            /* 0x2F34 */ s32 ddmDevilCount;  /* "DDM devil cnt" */
        } debugValues;                       /* values the debug flag menu edits, by its labels */
    };
    union {
        /* 0x44A0 */ u32 battleFlags;
        /* 0x44A0 */ u64 battleMask;      /* battleFlags (low word) and sprite.flags (high word) as one mask */
        struct {
            u32 unk44A0;
            /* 0x44A4 */ u32 flags;
        } sprite;
    };
    union {
        /* 0x44A8 */ u8 unk44a8[0x49B8 - 0x44A8];
        /* 0x44A8 */ u64 editorMask;     /* the battle editor's options, tested as one 64-bit mask */
        struct {
            /* 0x44A8 */ u32 flags;
            /* 0x44AC */ u32 flags44AC;
        } editorControl;
        struct {
            u8 unk44a8[0xC];
            /* 0x44B4 */ u8 rounds;       /* turns the enemies have ended */
            /* 0x44B5 */ u8 sideTurns;    /* turns either side has ended */
            /* 0x44B6 */ u8 difficulty;
            /* 0x44B7 */ u8 blocked;
        } encounterControl;
        struct {
            u8 unk44a8[0x410];
            /* 0x48B8 */ u32 minimumPercentApplied;   /* set once an affinity query raised its percent to the minimum */
        } affinity;
        struct {
            u8 prefix[0x48BC - 0x44A8];
            /* 0x48BC */ s32 ids[42]; /* encounter exclusion IDs, zero for an empty slot */
        } encounterExclusions;
        struct {
            u8 unk44a8[0x10];
            /* 0x44B8 */ BtlScriptStatusRecord records[128];
        } unitStatus;
        struct {
            u8 unk44a8[0x4968 - 0x44A8];
            /* 0x4968 */ s16 solid;        /* the icons that do not blink */
            /* 0x496A */ s16 total;        /* all icons; the difference is the blinking ones */
            /* 0x496C */ s16 shownSolid;   /* the pair the UI shows (btlShowPressTurns); the turn ends when it is 0 */
            s16 shownTotal;
            /* 0x4970 */ s16 startSolid;   /* the pair the side's turn began with */
            /* 0x4972 */ s16 startTotal;
        } pressTurns;
        struct {
            u8 unk44a8[0x4978 - 0x44A8];
            /* 0x4978 */ s32 complete;
        } completion;
    };
    /* 0x49B8 */ u32 unk49B8;
    /* 0x49BC */ u32 flags49BC;
    /* 0x49C0 */ s32 selectedGroup;  /* 0xff when no group is selected */
    /* 0x49C4 */ s8 supportTurn;     /* nonzero while the support unit still acts at the turn's end */
    /* 0x49C5 */ s8 hasActiveEntry;
    /* 0x49C6 */ u8 unk49C6[2];
    /* 0x49C8 */ s32 debugEnemySkill; /* the debug flag menu's "enemy skill" value */
    /* 0x49CC */ u8 unk49CC[4];
    /* 0x49D0 */ u64 flags49D0;
    /* 0x49D8 */ u8 unk49D8[4];
    /* 0x49DC */ u32 word49DC;
    /* 0x49E0 */ u32 pending;
    /* 0x49E4 */ u32 effectValue;       /* the battle effect value chosen by the effect starter */
    union {
        /* 0x49E8 */ u8 unk49E8[0x70];
        struct {
            /* 0x49E8 */ u8 unk49E8[0x24];
            /* 0x4A0C */ u32 baseColor[2];
            /* 0x4A14 */ u32 previousColor[2];
            /* 0x4A1C */ u32 color[2];
            /* 0x4A24 */ u32 mode[2];
            /* 0x4A2C */ u32 timer[2];
            /* 0x4A34 */ u32 parameters[2];
            /* 0x4A3C */ u32 palette[2];
        } slotColorFade;
        struct {
            u8 prefix49E8[0x68];
            /* 0x4A50 */ s32 damageControl; /* the debug flag menu's "damagecontrol" value */
        } debugControl;
        struct {
            u8 prefix49E8[0x14];
            /* 0x49FC */ u16 flags;
            /* 0x49FE */ u16 step;
            /* 0x4A00 */ u8 lock[1];
        } residentLoad;
    };
} BtlMainState;
typedef char BtlMainStateColorFadeOffsets[offsetof(BtlMainState, slotColorFade.baseColor) == 0x4A0C &&
    offsetof(BtlMainState, slotColorFade.palette) == 0x4A3C ? 1 : -1];
typedef char BtlMainStateResidentOffsets[
    offsetof(BtlMainState,residentResources.commonMessages)==0x2230 &&
    offsetof(BtlMainState,residentResources.legionMessages)==0x2248 &&
    offsetof(BtlMainState,residentResources.process)==0x2254 &&
    offsetof(BtlMainState,residentLoad.flags)==0x49FC &&
    offsetof(BtlMainState,residentLoad.step)==0x49FE &&
    offsetof(BtlMainState,residentLoad.lock)==0x4A00 ? 1 : -1];
typedef char BtlMainStateActionLoadOffsetCheck[offsetof(BtlMainState, actionLoad.slots) == 0x1FE4 &&
    offsetof(BtlMainState, actionLoad.resources) == 0x2134 && offsetof(BtlMainState, actionLoad.step) == 0x4450 &&
    offsetof(BtlMainState, actionLoad.selectedAction) == 0x4454 ? 1 : -1];
typedef char BtlMainStateLayoutCheck[
    sizeof(BtlMainState) == 0x4A58 && offsetof(BtlMainState, core.selectionIndex) == 0xC4 &&
    offsetof(BtlMainState, core.jobB) == 0x2C && offsetof(BtlMainState, core.freeOnEnd) == 0x60 &&
    offsetof(BtlMainState, core.firstBonus) == 0x80 && offsetof(BtlMainState, core.secondBonus) == 0x81 &&
    offsetof(BtlMainState, core.selectedIds) == 0x158 && offsetof(BtlMainState, targetSelect.job) == 0x1C &&
    offsetof(BtlMainState, unitTotal) == 0x1E84 && offsetof(BtlMainState, arrangement.file) == 0x1E88 &&
    offsetof(BtlMainState, actions) == 0x1E98 && offsetof(BtlMainState, groupCount) == 0x1E9C &&
    offsetof(BtlMainState, completedCount) == 0x1E9D && offsetof(BtlMainState, history) == 0x1FBC &&
    offsetof(BtlMainState, entries) == 0x1FC0 ? 1 : -1];
typedef char BtlMainStateHeadOffsetCheck[
    offsetof(BtlMainState, editor.job) == 0x58 && offsetof(BtlMainState, encounter.drawJob) == 8 &&
    offsetof(BtlMainState, encounter.encounterId) == 0xC0 && offsetof(BtlMainState, encounter.flags) == 0xE0 &&
    offsetof(BtlMainState, encounter.records) == 0x3F4 && offsetof(BtlMainState, debugMenu.command) == 0x2268 &&
    offsetof(BtlMainState, actionState.index) == 0x84 && offsetof(BtlMainState, actionState.mode) == 0x88 &&
    offsetof(BtlMainState, spriteSource.templateIndex) == 0xC0 && offsetof(BtlMainState, spriteSource.metadata) == 0x144 &&
    offsetof(BtlMainState, spriteSource.coordinates) == 0x158 ? 1 : -1];
typedef char BtlMainStateBodyOffsetCheck[
    offsetof(BtlMainState, activeCount.party) == 0x1FC4 && offsetof(BtlMainState, activeCount.enemies) == 0x1FC6 &&
    offsetof(BtlMainState, resolution.kind) == 0x1FC8 && offsetof(BtlMainState, pendingAction) == 0x1FD0 &&
    offsetof(BtlMainState, secondaryPendingAction) == 0x1FD8 && offsetof(BtlMainState, actionCleanup.resources) == 0x2134 &&
    offsetof(BtlMainState, actionCleanup.retainedIds) == 0x21DC && offsetof(BtlMainState, dialog.messageHandle) == 0x2230 &&
    offsetof(BtlMainState, talkResult.enemyId) == 0x225A && offsetof(BtlMainState, actionCleanup.selectedAction) == 0x4454 &&
    offsetof(BtlMainState, talkResult.outcome) == 0x225C && offsetof(BtlMainState, talkResult.event) == 0x2260 &&
    offsetof(BtlMainState, talkResult.highestLevel) == 0x226C &&
    offsetof(BtlMainState, actionCleanup.selectedResource) == 0x4458 ? 1 : -1];
typedef char BtlMainStateTailOffsetCheck[
    offsetof(BtlMainState, battleFlags) == 0x44A0 && offsetof(BtlMainState, battleMask) == 0x44A0 && offsetof(BtlMainState, sprite.flags) == 0x44A4 &&
    offsetof(BtlMainState, scenarioLocation.mapId) == 0xB8 && offsetof(BtlMainState, scenarioLocation.spawnId) == 0xBC &&
    offsetof(BtlMainState, residentResources.systematicTable) == 0x223C &&
    offsetof(BtlMainState, editorMask) == 0x44A8 && offsetof(BtlMainState, editorControl.flags) == 0x44A8 && offsetof(BtlMainState, editorControl.flags44AC) == 0x44AC &&
    offsetof(BtlMainState, encounterControl.blocked) == 0x44B7 && offsetof(BtlMainState, affinity.minimumPercentApplied) == 0x48B8 &&
    offsetof(BtlMainState, flags49BC) == 0x49BC && offsetof(BtlMainState, selectedGroup) == 0x49C0 &&
    offsetof(BtlMainState, hasActiveEntry) == 0x49C5 && offsetof(BtlMainState, flags49D0) == 0x49D0 &&
    offsetof(BtlMainState, effectValue) == 0x49E4 ? 1 : -1];
typedef char BtlMainStateViewOffsetCheck[
    offsetof(BtlMainState, core.mode) == 0x64 && offsetof(BtlMainState, devil.devilId) == 0xF2 &&
    offsetof(BtlMainState, encounter.flagsE4) == 0xE4 && offsetof(BtlMainState, dialog.messageWindow) == 0x2234 &&
    offsetof(BtlMainState, turnOrder.order) == 0x2F06 && offsetof(BtlMainState, pressTurns.solid) == 0x4968 &&
    offsetof(BtlMainState, pressTurns.total) == 0x496A && offsetof(BtlMainState, pressTurns.startSolid) == 0x4970 &&
    offsetof(BtlMainState, pressTurns.startTotal) == 0x4972 &&
    offsetof(BtlMainState, encounterControl.rounds) == 0x44B4 &&
    offsetof(BtlMainState, encounterControl.sideTurns) == 0x44B5 &&
    offsetof(BtlMainState, encounterControl.difficulty) == 0x44B6 &&
    offsetof(BtlMainState, unitStatus.records) == 0x44B8 && offsetof(BtlMainState, pending) == 0x49E0 &&
    offsetof(BtlMainState, resolution.second) == 0x1FCA && offsetof(BtlMainState, word49DC) == 0x49DC &&
    offsetof(BtlMainState, completion.complete) == 0x4978 ? 1 : -1];

struct BtlCombatantEntryA;
struct BattleRosterRecordA;

/* The command block and the auxiliary message it accompanies. */
typedef struct BtlCommandMessageStateA {
    /* 0x000 */ u32 commandWords[4];
    union {
        /* 0x010 */ u8 unk010[0x25C];
        struct {
            /* 0x010 */ u8 unk010BeforeCommand[0x258];
            /* 0x268 */ u32 currentCommand;
        } command;
    };
    /* 0x26C */ u32 auxiliaryMessage;
} BtlCommandMessageStateA;
typedef char BtlCommandMessageCurrentCommandOffsetCheck[
    offsetof(BtlCommandMessageStateA, command.currentCommand) == 0x268 &&
    sizeof(BtlCommandMessageStateA) == 0x270 ? 1 : -1];

struct BattleCleanupResource {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ s32 id;
};
struct BattleCleanupRecord {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ s32 id;
    /* 0x08 */ u8 unk08[0x40];
};

struct BattleEncounterSlotA {
    s32 id;
    s16 listedId;
    s8 category;
    u8 padding[0x19];
};

/* The battle's reward totals (Apocalypse, BtlMainStateA + 0x1B0): up to six dropped items with their counts, the
 * money and experience, and the highest enemy level. */
typedef struct BattleRewardsA {
    /* 0x00 */ s32 itemIds[6];
    /* 0x18 */ s32 itemCounts[6];
    /* 0x30 */ s32 money;
    /* 0x34 */ s32 experience;
    /* 0x38 */ u32 maxLevel;
} BattleRewardsA;

/* The same block in Apocalypse. */
typedef struct BtlMainStateA {
    /* 0x0000 */ u32 job;         /* job that runs the battle */
    union {
        /* 0x0004 */ u8 unk0004[0x48];
        struct {
            u8 prefix[4];
            /* 0x0008 */ u32 job;
        } encounterTask;
        struct {
            u8 prefix[0x3C];
            /* 0x0040 */ u32 job;     /* the task of a negotiation (battle/btlTalk.h) */
        } talkTask;
        struct {
            u8 prefix[0x38];
            /* 0x003C */ u32 job;    /* btlTargetSelect calculation task */
        } targetSelect;
    };
    /* 0x004C */ u32 jobB;        /* second job */
    union {
        /* 0x0050 */ u8 unk0050[0x34];
        struct {
            u8 unk0050BeforeDrawJob[0x28];
            /* 0x0078 */ u32 drawJob;
            /* 0x007C */ u32 editorJob;
            /* 0x0080 */ u32 menuJob;
        } uiJobs;
        struct {
            u8 prefix[0x08];
            /* 0x0058 */ u32 effectJob; /* btlUnit calculation task */
        } effectTasks;
        struct {
            u8 prefix[4];
            /* 0x0054 */ u32 job;
        } stageTask;
    };
    /* 0x0084 */ u8 freeOnEnd;    /* 0 = keep the block after the job ends */
    /* 0x0085 */ u8 unk0085[3];
    /* 0x0088 */ s32 unk0088;
    union {
        /* 0x008C */ u8 unk008C[0x1E34];
        /* 0x008C */ u32 phase;
        struct {
            u8 prefix[0xC];
            /* 0x0098 */ u32 frame;
        } timing;
        struct {
            u8 prefix[0x14];
            /* 0x00A0 */ s8 firstBonus;
            /* 0x00A1 */ s8 secondBonus;
        } statBonus;
        struct {
            u8 prefix[0x94];
            /* 0x0120 */ u8 kind;           /* an ailment kind the battle favours, 0 for none */
            u8 unused;
            /* 0x0122 */ s8 bonus;          /* added to its chance (btlRollAilments) */
        } favouredAilment;
        struct {
            u8 unk008C[0x80];
            /* 0x010C */ u32 statusFlags;
            /* 0x0110 */ u32 controlFlags;
            u8 unk0114[0x40];
            /* 0x0154 */ s32 mode;
        } encounter;
        struct {
            u8 prefix[0x60];
            /* 0x00EC */ s32 id;
        } encounterSelection;
        struct {
            u8 prefix[0xA0];
            /* 0x012C */ s32 row;    /* 1-based row of the "WPartyData" table (0x4E) the battle is fought with, 0 = the player's party */
        } fixedParty;
        struct {
            u8 prefix[0x3A4];
            /* 0x0430 */ BattleEncounterSlotA entries[50];
        } encounterSlots;
        struct {
            /* 0x008C */ u8 unk008C[0x1C];
            /* 0x00A8 */ u32 mode;
            /* 0x00AC */ s32 availabilityOverride; /* 1 permits the kind-9 list entry */
            /* 0x00B0 */ u8 unk00B0[4];
            /* 0x00B4 */ s32 overrideTurns; /* with availabilityOverride 2: the party's turns until the entry is back */
            /* 0x00B8 */ u8 unk00B8[0x28];
            /* 0x00E0 */ s16 partyListCount; /* entries of the command menu's party list (btlCommandMenuSetupLists) */
            /* 0x00E2 */ u8 unk00E2[2];
            /* 0x00E4 */ s32 unk00E4;      /* 1: a surviving protected target switches the command mode to 13 (btlUnitLandHit) */
        } commandFilter;
        struct {
            u8 prefix[0x11C];
            /* 0x01A8 */ s32 waitCount;   /* positive while the turn's end has to wait (main state 9) */
        } turnEnd;
        struct {
            /* 0x008C */ u8 unk008C[0x18];
            /* 0x00A4 */ u32 currentSlot;
        } unitRecord;
        struct {
            u8 prefix[0x60];
            /* 0x00EC */ s32 first;
            /* 0x00F0 */ s32 currentAction;
            u8 unk00F4[0x18];
            /* 0x010C */ s32 second;
        } activity;
        struct {
            u8 prefix[0x68];
            /* 0x00F4 */ struct {
                u8 unk00[0x20];
                /* 0x0114 */ s8 stageId;
                /* 0x0115 */ s8 stageVariant;
                u8 unk22[2];
            } prepared;
            u8 unk118[0x60];
            /* 0x0178 */ BtlStageIdPair identifiers;
        } stageSetup;
        struct {
            u8 prefix[0x92];
            /* 0x011E */ u16 devilId;
        } devil;
        struct {
            u8 prefix[0x124];
            /* 0x01B0 */ BattleRewardsA totals;  /* what the defeated enemies leave (battleAddEnemyRewards adds each one's) */
        } rewards;
        struct {
            u8 prefix[0x64];
            s32 secondaryId; /* 0xF0 */
            u8 unk0F4[0x54];
            u16 chance; /* 0x148 */
            u16 id; /* 0x14A */
            u16 alternateChance; /* 0x14C */
            u16 alternateId; /* 0x14E */
            u8 unk150[0x30];
            u32 group; /* 0x180 */
            u32 variant; /* 0x184 */
        } reinforcement;
    };
    /* 0x1EC0 */ s16 unk1EC0;
    /* 0x1EC2 */ u8 unk1EC2[2];
    /* 0x1EC4 */ void *arrangementFile; /* the encounter's loaded arrangement file, NULL until it arrives */
    /* 0x1EC8 */ u8 unk1EC8[0xC];
    union {
        /* 0x1ED4 */ u32 unk1ED4;
        /* 0x1ED4 */ BattleRosterRecordA *roster;
    };
    union {
        /* 0x1ED8 */ u8 unk1ed8[0x124];
        struct {
            u8 prefix[0x120];
            /* 0x1FF8 */ struct BattleRosterCacheEntry *entries;
        } rosterCache;
        struct {
            u32 unk1ed8;
            /* 0x1EDC */ s32 markerTimer;
        } drawCounters;
        struct {
            u8 prefix[8];
            /* 0x1EE0 */ BattleRosterCacheSnapshotA saved;
        } rosterSnapshot;
        struct {
            /* 0x1ED8 */ u8 unk1ED8;
            /* 0x1ED9 */ u8 count;
        } flaggedRoster;
    };
    /* 0x1FFC */ BtlCombatantEntryA* entries;
    union {
        /* 0x2000 */ u8 unk2000[0x2cd0];
        /* 0x2000 */ u32 commandWords[4]; /* pending command is low/high words [2]/[3] */
        /* 0x2000 */ BtlCommandMessageStateA commandMessage;
        struct {
            /* 0x2000 */ s16 units;       /* live entries of the party's side and guests aside */
            /* 0x2002 */ s16 present;     /* live entries with the present flag */
        } entryCounts;
        struct {
            u8 prefix[4];
            /* 0x2004 */ s16 selection;
            u8 unk2006[2];
            /* 0x2008 */ u64 extraTargets;  /* the second mask the target panel reports (btlUnitTargetPanelStep) */
        } commandEntry;
        struct {
            u8 prefix[0x2C70];
            /* 0x4C70 */ s16 solid;        /* the icons that do not blink */
            /* 0x4C72 */ s16 total;        /* all icons; the difference is the blinking ones */
            /* 0x4C74 */ s16 shownSolid;   /* the pair the UI shows (btlShowPressTurns); the turn ends when it is 0 */
            /* 0x4C76 */ s16 shownTotal;
            /* 0x4C78 */ s16 startSolid;   /* the pair the side's turn began with */
            /* 0x4C7A */ s16 startTotal;
        } pressTurns;
        struct {
            /* 0x2000 */ u8 unk2000BeforePending[0x410];
            /* 0x2410 */ BtlPendingCommand *commands;
            /* 0x2414 */ s32 count;
        } pendingCommands;
        struct {
            /* 0x2000 */ u8 prefix[0x418];
            /* 0x2418 */ BattleRetainedRosterEntry entries[109];
        } retainedRoster;
        struct {
            /* 0x2000 */ u8 prefix[0x356];
            /* 0x2356 */ s16 enemyId;      /* listed id of the enemy the talk is held with */
            /* 0x2358 */ s32 outcome;      /* how it ended (battle/btlTalk.h): BtlTalkOutcome, */
            /* 0x235C */ u32 event;        /* BtlTalkEvent */
            /* 0x2360 */ s32 target;       /* and BtlTalkTarget */
            /* 0x2364 */ u32 unk2364;
            /* 0x2368 */ s32 highestLevel; /* of the enemies talked to in this battle */
        } talkResult;
        struct {
            /* 0x2000 */ u8 unk2000BeforeBustupIndex[0x364];
            /* 0x2364 */ s32 bustupIndex;
        } negotiation;
        struct {
            /* 0x2000 */ u8 unk2000BeforeHelp[0x268];
            /* 0x2268 */ u32 context;
            /* 0x226C */ u8 unk226C[0xC];
            /* 0x2278 */ void *guestQuestMessages; /* event/quest/SubQuestGuest.mbm */
        } helpMessages;
        struct {
            u8 unk2000[0x25a0];
            /* 0x45A0 */ u32 words[2];
        } stateFlags;
        struct {
            u8 unk2000[0x25a0];
            /* 0x45A0 */ u64 bits;
        } stateFlags64;
        struct {
            u8 unk2000[0x25a8];
            union {
                /* 0x45A8 */ u32 words[2];
                /* 0x45A8 */ u64 bits;
            };
        } markerMasks;
        struct {
            u8 unk2000[0x25BB];
            /* 0x45BB */ u8 disabled;
        } encounterGate;
        struct {
            u8 prefix[0x25B8];
            /* 0x45B8 */ u8 rounds;       /* turns the enemies have ended */
            /* 0x45B9 */ u8 sideTurns;    /* turns either side has ended */
        } turnCounts;
        struct {
            /* 0x2000 */ u8 unk2000BeforeSort[0x1006];
            /* 0x3006 */ s16 indices[12];
            /* 0x301E */ s16 position;   /* the slot of `indices` acting now */
        } turnOrder;
        struct {
            /* 0x2000 */ u8 unk2000BeforeEnvironment[0x2BC];
            /* 0x22BC */ u32 *owner;
            /* 0x22C0 */ u8 unk22C0[0xC];
            /* 0x22CC */ u8 loaded;
            /* 0x22CD */ u8 ready;
        } environmentModel;
        struct {
            /* 0x2000 */ u8 unk2000BeforeEventModel[0x298];
            /* 0x2298 */ u32 *owner;
            /* 0x229C */ u8 unk229C[0x18];
            /* 0x22B4 */ u8 loaded;
        } eventModel;
        struct {
            /* 0x2000 */ u8 prefix[0x340];
            /* 0x2340 */ u8 enabled[4];
            /* 0x2344 */ s16 actorOffsets[4];
            /* 0x234C */ u8 unk234C[4];
            /* 0x2350 */ s32 animationOverride; /* sent once in place of a motion step's animation, -1 = none */
        } reflectedSlots;
        struct {
            /* 0x2000 */ u8 unk2000BeforeMotionFile[0x294];
            /* 0x2294 */ void *file;            /* the motion data file: table 0 BattleMotionSelection, then BattleMotionSequence tables */
        } motionTable;
        struct {
            /* 0x2000 */ u8 unk2000BeforeResources[0x16C];
            /* 0x216C */ BattleCleanupResource* resources[42];
            /* 0x2214 */ s16 retainedIds[42];
            /* 0x2268 */ u8 unk2268[0xDD0];
            /* 0x3038 */ void* buffer;
            /* 0x303C */ u8 unk303C[0x640];
            /* 0x367C */ BattleCleanupRecord records[50];
        } resourceCleanup;
        struct {
            /* 0x2000 */ u8 unk2000BeforeRetirement[0x2554];
            /* 0x4554 */ s32 index;
            /* 0x4558 */ BattleCleanupResource *resource;
        } retiredUnit;
        /* The summon effect's load (btlSummonLoadAndSpawn, the twin of Shin Megami Tensei IV's btlSummonLoadAndSpawn): the
         * load slots before the resources, the load's step and what it spawned. */
        struct {
            /* 0x2000 */ u8 unk2000BeforeActionLoad[0x1C];
            /* 0x201C */ BtlActionLoadSlot slots[42]; /* slots[0] tracks the summon's resource */
            /* 0x216C */ BattleCleanupResource *resources[42];
            /* 0x2214 */ u8 unk2214[0x233C];
            /* 0x4550 */ u8 step;              /* 0: find or request the resource, 1: wait for it and spawn */
            /* 0x4551 */ u8 unk4551[3];
            /* 0x4554 */ s32 selectedAction;   /* the roster record spawned, -1 while none */
            /* 0x4558 */ BattleCleanupResource *selectedResource;
        } actionLoad;
        struct {
            u8 prefix[0x1030];
            u32 state; /* 0x3030 */
        } reinforcementState;
        struct {
            u8 prefix[0x25B9];
            u8 chanceBonus; /* 0x45B9 */
        } reinforcementChance;
        struct {
            u8 prefix[0x2554];
            s32 result; /* 0x4554 */
        } outcome;
        struct {
            u8 prefix[0x255C];
            BattleCountSlot slots[16]; /* 0x455C */
        } counters;
        struct {
            u8 prefix[0x25C0];
            BtlScriptStatusRecordA records[128]; /* 0x45C0 */
        } history;
        struct {
            u8 prefix[0x2CCC];
            s32 index; /* 0x4CCC, 0xFF when none */
        } selectedEntry;
        struct {
            u8 prefix[0x2C80];
            s32 kind; /* 0x4C80 */
            /* 0x4C84 */ u8 cameraHeld; /* a motion sequence's camera switch holds the camera (btlRosterMotionStepSequence) */
        } gameOver;
        struct {
            u8 prefix[0x25BA];
            u8 count; /* 0x45BA */
        } escapes;
        struct {
            u8 prefix[0x102C];
            /* 0x302C */ s32 lastSaveTime;   /* "last save time" */
            /* 0x3030 */ u32 unk3030;
            /* 0x3034 */ s32 ddmDevilCount;  /* "DDM devil cnt" */
        } debugValues;                       /* values the debug flag menu edits, by its labels */
        struct {
            u8 prefix[0x4BC0 - 0x2000];
            /* 0x4BC0 */ u32 minimumPercentApplied; /* IV's affinity.minimumPercentApplied: an attack pierced */
            /* 0x4BC4 */ s32 ids[42]; /* encounter exclusion IDs, zero for an empty slot */
        } encounterExclusions;
    };
    /* 0x4CD0 */ u8 guestPresent;  /* nonzero while a guest fights with the party */
    /* 0x4CD1 */ s8 unk4cd1;
    /* 0x4CD2 */ u8 unk4cd2[2];
    /* 0x4CD4 */ s32 debugEnemySkill; /* the debug flag menu's "enemy skill" value */
    /* 0x4CD8 */ u64 scriptFlags;
    /* 0x4CE0 */ s32 turnCount;    /* turns of either side since it was started, -1 = not counting */
    /* 0x4CE4 */ s32 currentSoundId; /* the sound btlSwitchId4CE4 last started, -1 = none */
    /* 0x4CE8 */ s32 actionSoundId;  /* the sound an action switches to (btlUnitStartAction) */
    /* 0x4CEC */ s32 specialEffect; /* effect handle for the special combatant, 0 = none */
} BtlMainStateA;

typedef char BattleEncounterExclusionsLayoutCheck[
    offsetof(BtlMainState, encounterExclusions.ids) == 0x48BC &&
    offsetof(BtlMainStateA, encounterExclusions.ids) == 0x4BC4 ? 1 : -1];

/* The inlined body of pairedEntryTableContains in both games. */
template <class MainState>
static __inline s32 btlPairedEntryTableContains(const MainState *state, s32 id)
{
    enum { EXCLUSION_COUNT = sizeof(state->encounterExclusions.ids) / sizeof(s32) };
    for (s32 i = 0; i < EXCLUSION_COUNT; i += 2) {
        if (state->encounterExclusions.ids[i] == id || state->encounterExclusions.ids[i + 1] == id) {
            return 1;
        }
    }
    return 0;
}

typedef char BtlMainStateADebugValueOffsetCheck[
    offsetof(BtlMainStateA, debugValues.lastSaveTime) == 0x302C &&
    offsetof(BtlMainStateA, debugValues.ddmDevilCount) == 0x3034 &&
    offsetof(BtlMainStateA, debugEnemySkill) == 0x4CD4 && offsetof(BtlMainStateA, scriptFlags) == 0x4CD8 ? 1 : -1];
typedef char BtlMainStateABattleMaskViewOffsetCheck[
    offsetof(BtlMainStateA, activity.first) == 0xEC && offsetof(BtlMainStateA, activity.currentAction) == 0xF0 &&
    offsetof(BtlMainStateA, activity.second) == 0x10C && sizeof(BattleCountSlot) == 4 &&
    offsetof(BtlMainStateA, outcome.result) == 0x4554 && offsetof(BtlMainStateA, counters.slots) == 0x455C &&
    offsetof(BtlMainStateA, history.records) == 0x45C0 && offsetof(BtlMainStateA, selectedEntry.index) == 0x4CCC &&
    offsetof(BtlMainStateA, pressTurns.startSolid) == 0x4C78 && offsetof(BtlMainStateA, devil.devilId) == 0x11E &&
    offsetof(BtlMainStateA, scriptFlags) == 0x4CD8 && offsetof(BtlMainStateA, timing.frame) == 0x98 &&
    offsetof(BtlMainStateA, gameOver.kind) == 0x4C80 && offsetof(BtlMainStateA, escapes.count) == 0x45BA &&
    offsetof(BtlMainStateA, statBonus.firstBonus) == 0xA0 && offsetof(BtlMainStateA, statBonus.secondBonus) == 0xA1 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStageSetupOffsetCheck[
    offsetof(BtlMainState, stageSetup.job) == 0x30 &&
    offsetof(BtlMainState, stageSetup.description) == 0xC8 &&
    offsetof(BtlMainState, stageSetup.defaultStage) == 0xE7 &&
    offsetof(BtlMainState, stageSetup.identifiers) == 0x13C &&
    offsetof(BtlMainStateA, stageTask.job) == 0x54 &&
    offsetof(BtlMainStateA, stageSetup.prepared) == 0xF4 &&
    offsetof(BtlMainStateA, stageSetup.prepared.stageId) == 0x114 &&
    offsetof(BtlMainStateA, stageSetup.identifiers) == 0x178 ? 1 : -1];
typedef char BtlMainStateAUiDrawJobOffsetCheck[
    offsetof(BtlMainStateA, uiJobs.drawJob) == 0x78 && sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAAuxiliaryTaskOffsetCheck[
    offsetof(BtlMainStateA, talkTask.job) == 0x40 ? 1 : -1];
typedef char BtlMainStateAEnvironmentModelOffsetCheck[
    offsetof(BtlMainStateA, environmentModel.owner) == 0x22BC &&
    offsetof(BtlMainStateA, environmentModel.loaded) == 0x22CC &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAEventModelOffsetCheck[
    offsetof(BtlMainStateA, eventModel.owner) == 0x2298 &&
    offsetof(BtlMainStateA, eventModel.loaded) == 0x22B4 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAReflectedSlotOffsetCheck[
    offsetof(BtlMainStateA, environmentModel.ready) == 0x22CD &&
    offsetof(BtlMainStateA, reflectedSlots.enabled) == 0x2340 &&
    offsetof(BtlMainStateA, reflectedSlots.actorOffsets) == 0x2344 &&
    offsetof(BtlMainStateA, reflectedSlots.animationOverride) == 0x2350 &&
    offsetof(BtlMainStateA, motionTable.file) == 0x2294 && offsetof(BtlMainStateA, gameOver.cameraHeld) == 0x4C84 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateARetainedRosterOffsetCheck[
    offsetof(BtlMainStateA, retainedRoster.entries) == 0x2418 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateARosterCacheOffsetCheck[
    offsetof(BtlMainStateA, rosterCache.entries) == 0x1FF8 ? 1 : -1];

typedef char BtlMainStateARosterSnapshotOffsetCheck[
    offsetof(BtlMainStateA, rosterSnapshot.saved) == 0x1EE0 ? 1 : -1];
typedef char BtlMainStateASpecialEffectOffsetCheck[
    offsetof(BtlMainStateA, specialEffect) == 0x4CEC && offsetof(BtlMainStateA, unk0088) == 0x88 &&
    offsetof(BtlMainStateA, entries) == 0x1FFC && offsetof(BtlMainStateA, turnOrder.position) == 0x301E &&
    offsetof(BtlMainStateA, unk1EC0) == 0x1EC0 && offsetof(BtlMainStateA, talkResult.enemyId) == 0x2356 &&
    offsetof(BtlMainStateA, stateFlags64.bits) == 0x45A0 ? 1 : -1];
typedef char BtlMainStateAEncounterOffsetCheck[
    offsetof(BtlMainStateA, encounter.statusFlags) == 0x10C &&
    offsetof(BtlMainStateA, encounter.controlFlags) == 0x110 &&
    offsetof(BtlMainStateA, encounter.mode) == 0x154 &&
    offsetof(BtlMainStateA, encounterGate.disabled) == 0x45BB &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAEncounterSlotsOffsetCheck[
    sizeof(BattleEncounterSlotA) == 0x20 && offsetof(BattleEncounterSlotA, category) == 6 &&
    offsetof(BtlMainStateA, encounterSelection.id) == 0xEC &&
    offsetof(BtlMainStateA, encounterSlots.entries) == 0x430 && sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAEncounterTaskOffsetCheck[
    offsetof(BtlMainStateA, encounterTask.job) == 8 && sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateACompletionOffsetCheck[
    offsetof(BtlMainStateA, commandEntry.selection) == 0x2004 &&
    offsetof(BtlMainStateA, commandEntry.extraTargets) == 0x2008 &&
    offsetof(BtlMainStateA, pressTurns.shownSolid) == 0x4C74 ? 1 : -1];
typedef char BtlMainStateAPendingCommandOffsetsCheck[
    offsetof(BtlMainStateA, commandFilter.mode) == 0xA8 &&
    offsetof(BtlMainStateA, commandFilter.availabilityOverride) == 0xAC &&
    offsetof(BtlMainStateA, pendingCommands.commands) == 0x2410 &&
    offsetof(BtlMainStateA, pendingCommands.count) == 0x2414 &&
    offsetof(BtlMainStateA, markerMasks.bits) == 0x45A8 ? 1 : -1];
typedef char BtlMainStateACurrentSlotOffsetCheck[
    offsetof(BtlMainStateA, unitRecord.currentSlot) == 0xA4 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAEditorJobOffsetCheck[
    offsetof(BtlMainStateA, uiJobs.editorJob) == 0x7C &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateANegotiationOffsetsCheck[
    offsetof(BtlMainStateA, uiJobs.menuJob) == 0x80 &&
    offsetof(BtlMainStateA, negotiation.bustupIndex) == 0x2364 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAResourceCleanupOffsetCheck[
    offsetof(BtlMainStateA, resourceCleanup.resources) == 0x216C &&
    offsetof(BtlMainStateA, resourceCleanup.retainedIds) == 0x2214 &&
    offsetof(BtlMainStateA, resourceCleanup.buffer) == 0x3038 &&
    offsetof(BtlMainStateA, resourceCleanup.records) == 0x367C &&
    sizeof(BattleCleanupRecord) == 0x48 && sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateARetiredUnitOffsets[
    offsetof(BtlMainStateA, retiredUnit.index) == 0x4554 &&
    offsetof(BtlMainStateA, retiredUnit.resource) == 0x4558 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];
typedef char BtlMainStateAHelpContextOffsetCheck[
    offsetof(BtlMainStateA, helpMessages.context) == 0x2268 &&
    offsetof(BtlMainStateA, helpMessages.guestQuestMessages) == 0x2278 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];

/* Party entries share a 300-byte stride; the checked sub-object begins at 0x68. */
typedef struct BtlPartySubA {
    /* 0x00 */ u8 unk00[0x62];
    /* 0x62 */ u16 unk62;
} BtlPartySubA;

typedef struct BtlPartyEntryA {
    /* 0x000 */ u8 unk000[0x68];
    /* 0x068 */ BtlPartySubA sub;
    /* 0x0CC */ u8 unk0CC[0x60];
} BtlPartyEntryA;

typedef struct BtlPartyBlockA {
    /* 0x0000 */ u8 unk0000[0x1CA3];
    /* 0x1CA3 */ u8 count;
} BtlPartyBlockA;

/* Known prefix of the Apocalypse module global, including combatant and survival masks. */
typedef struct BtlMainGlobalsA {
    /* 0x00 */ BtlMainStateA *state;
    /* 0x04 */ u8 unk04[8];
    union {
        /* 0x0C */ BtlPartyBlockA *party;
        /* 0x0C */ struct SavePartySectionA *partyTable; /* the fixed party: a whole party section, kept between battles */
    };
    union {
        /* 0x10 */ void *shared1;
        /* 0x10 */ u8 *partyFlags;                     /* the fixed party's flag values (0x10B8 bytes) */
    };
    union {
        /* 0x14 */ u32 unk14;
        /* 0x14 */ void *partySubject;
        /* 0x14 */ struct SlotRecordA *partyLeader;    /* the fixed party's first unit */
    };
    /* 0x18 */ struct SavePartySectionA *playerTable; /* the player's own party section while the fixed party replaces it */
    /* 0x1C */ u8 *playerFlags;                        /* the player's own flag values */
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ u32 unk24;
    union {
        /* 0x28 */ u8 unk28[0x38];
        struct {
            u8 unk28[0x30];
            /* 0x58 */ u64 required;
        } combatantMasks;
        struct {
            /* 0x28 */ void *files[10];  /* the resident battle files (FUN_003f0794) */
        } resident;
        struct {
            u8 unk28[0x28];
            /* 0x50 */ s32 forcedUnitId; /* the unit the initial party forces (battleInitializeEnemyFormation) */
        } initialParty;
    };
    /* 0x60 */ u64 actorCategories[4];
    /* 0x80 */ u64 exclusionMask;
    /* 0x88 */ u64 selectionMask;
    union {
        /* 0x090 */ u8 unk090[0xA8];
        struct {
            /* 0x090 */ u8 unk090BeforeTurnOrder[0x18];
            /* 0x0A8 */ u64 excluded;
        } turnOrderMasks;
        struct {
            /* 0x090 */ u64 recruited;     /* entry flags battleTryRecruitEnemy sets once an enemy agrees to join */
            u8 unk098[8];
            /* 0x0A0 */ u64 recruitRolled; /* entry flags it sets when it rolls for an enemy */
        } recruitMasks;
        struct {
            /* 0x090 */ u8 unk090BeforeSummon[8];
            /* 0x098 */ u64 summoned;      /* entry flags a summoned unit's entry starts with, besides `required` */
        } summonMasks;
        struct {
            /* 0x090 */ u8 unk090[0x28];
            /* 0x0B8 */ u64 excluded;
        } compatibility;
        struct {
            /* 0x090 */ u8 unk090BeforeTransition[0x78];
            /* 0x108 */ u64 mask;
        } transition;
        struct {
            u8 prefix[0x70];
            /* 0x100 */ u64 blocked;
        } voiceBlocking;
        struct {
            u8 prefix[0x40];
            /* 0x0D0 */ u64 mask;
        } partyTarget;
        struct {
            u8 prefix[0xA0];
            /* 0x130 */ u64 mask;
        } fixedScore;
    };
    /* 0x138 */ u64 suppressionMask;
    union {
        /* 0x140 */ u8 unk140[0x88];
        struct {
            /* 0x140 */ u8 unk140BeforeQueue[0x78];
            /* 0x1B8 */ u64 queuedSkillMask;
        } skillQueue;
        struct {
            /* 0x140 */ u8 unk140BeforeSelectionGate[0x50];
            /* 0x190 */ u32 words[2];
        } selectionGate;
        struct {
            /* 0x140 */ u8 unk140BeforeSelectionGate[0x50];
            /* 0x190 */ u64 bits;
        } selectionGate64;
        struct {
            u8 prefix[0x28];
            /* 0x168 */ u64 attempted;
        } voiceState;
        struct {
            u8 prefix[0x68];
            /* 0x1A8 */ u64 mask;
        } randomTarget;
        struct {
            u8 prefix[0x80];
            /* 0x1C0 */ u64 mask;
        } fullRoster;
        struct {
            u8 prefix[0x10];
            /* 0x150 */ u64 mask;  /* set once the turn order has moved on (IV: battleMask 0x1000000) */
        } orderAdvanced;
    };
    /* 0x1C8 */ u64 suppressDefeat;
    /* 0x1D0 */ u8 unk1D0[0x20];
    /* 0x1F0 */ u64 markerHoldOrder;  /* the marker that holds the turn order (IV: editor flag 0x10) */
} BtlMainGlobalsA;
typedef char BtlMainGlobalsASizeCheck[sizeof(BtlMainGlobalsA) == 0x1F8 ? 1 : -1];
typedef char BtlMainPhaseTransitionOffsetsCheck[
    offsetof(BtlMainStateA, phase) == 0x8C &&
    offsetof(BtlMainGlobalsA, transition.mask) == 0x108 &&
    sizeof(BtlMainStateA) == 0x4CF0 && sizeof(BtlMainGlobalsA) == 0x1F8 ? 1 : -1];
typedef char BtlMainSelectionMaskOffsetCheck[offsetof(BtlMainGlobalsA, selectionMask) == 0x88 ? 1 : -1];
typedef char BtlMainSuppressionMaskOffsetCheck[offsetof(BtlMainGlobalsA, suppressionMask) == 0x138 ? 1 : -1];
typedef char BtlMainSuppressDefeatOffsetCheck[offsetof(BtlMainGlobalsA, suppressDefeat) == 0x1C8 ? 1 : -1];
typedef char BtlMainOrderMaskOffsetsCheck[offsetof(BtlMainGlobalsA, orderAdvanced.mask) == 0x150 &&
    offsetof(BtlMainGlobalsA, markerHoldOrder) == 0x1F0 ? 1 : -1];
typedef char BtlMainTurnOrderMaskOffsetCheck[offsetof(BtlMainGlobalsA, turnOrderMasks.excluded) == 0xA8 ? 1 : -1];
typedef char BtlMainCompatibilityMaskOffsetCheck[
    offsetof(BtlMainGlobalsA, compatibility.excluded) == 0xB8 ? 1 : -1];
typedef char BtlMainQueuedSkillMaskOffsetCheck[offsetof(BtlMainGlobalsA, skillQueue.queuedSkillMask) == 0x1B8 ? 1 : -1];
typedef char BtlMainSelectionGateOffsetCheck[
    offsetof(BtlMainGlobalsA, selectionGate.words) == 0x190 &&
    sizeof(BtlMainGlobalsA) == 0x1F8 ? 1 : -1];
typedef char BtlMainVoiceStateOffsetsCheck[
    offsetof(BtlMainStateA, turnCounts.rounds) == 0x45B8 &&
    offsetof(BtlMainGlobalsA, voiceBlocking.blocked) == 0x100 &&
    offsetof(BtlMainGlobalsA, voiceState.attempted) == 0x168 &&
    sizeof(BtlMainStateA) == 0x4CF0 && sizeof(BtlMainGlobalsA) == 0x1F8 ? 1 : -1];
typedef char BtlMainStateAPressTurnsOffsetCheck[
    offsetof(BtlMainStateA, pressTurns.solid) == 0x4C70 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];

/* A step block the battle updates, as FUN_004d7fe4 sees it (Apocalypse). */
typedef struct BtlStep {
    /* 0x00 */ u32 state;
    union {
        /* 0x04 */ u8 unk04[0x28];
        struct {
            /* 0x04 */ u32 fileHandle; /* the buffer of the file the step loads (contentRequestStart) */
            /* 0x08 */ u8 unk08[4];
            /* 0x0C */ u32 unk0C;
            /* 0x10 */ u32 unk10;
        } counters;
        struct {
            /* 0x04 */ u8 unk04[0x10];
            /* 0x14 */ u32 scriptEntry;
            /* 0x18 */ u8 unk18[8];
            /* 0x20 */ s32 selectedIndex;
            /* 0x24 */ u32 kind;
            /* 0x28 */ u32 pendingChanges;
        } completion;
    };
    /* 0x2C */ u8 unk2C;
} BtlStep;
typedef char BtlStepCounterOffsetsCheck[
    sizeof(BtlStep) == 0x30 && offsetof(BtlStep, counters.unk0C) == 0xC &&
    offsetof(BtlStep, counters.unk10) == 0x10 ? 1 : -1];
typedef char BtlStepCompletionOffsetsCheck[
    offsetof(BtlStep, completion.scriptEntry) == 0x14 &&
    offsetof(BtlStep, completion.selectedIndex) == 0x20 &&
    offsetof(BtlStep, completion.kind) == 0x24 &&
    offsetof(BtlStep, completion.pendingChanges) == 0x28 &&
    sizeof(BtlStep) == 0x30 ? 1 : -1];

/* Moves the step to `state` with both of its counters cleared (the encounter transitions end so
 * before running the next state's handler). */
static __inline void btlStepEnter(BtlStep *step, u32 state)
{
    step->counters.unk10 = 0;
    step->counters.unk0C = 0;
    step->state = state;
}

typedef char BtlMainStateARewardsOffsetCheck[
    offsetof(BtlMainStateA, rewards.totals) == 0x1B0 && sizeof(BattleRewardsA) == 0x3C ? 1 : -1];

typedef char BtlMainStateAActionLoadOffsetCheck[offsetof(BtlMainStateA, actionLoad.slots) == 0x201C &&
    offsetof(BtlMainStateA, actionLoad.resources) == 0x216C && offsetof(BtlMainStateA, actionLoad.step) == 0x4550 &&
    offsetof(BtlMainStateA, actionLoad.selectedAction) == 0x4554 &&
    offsetof(BtlMainGlobalsA, summonMasks.summoned) == 0x98 ? 1 : -1];
typedef char BtlMainStateAFlaggedRosterCountOffsetCheck[
    offsetof(BtlMainStateA, flaggedRoster.count) == 0x1ED9 ? 1 : -1];

/* A battle block reached through g_btlAux (Apocalypse). */
typedef struct BtlAuxA {
    /* 0x0000 */ u8 unk0000[0x3050];
    /* 0x3050 */ s32 unk3050;
} BtlAuxA;

extern "C" bool battlePartyIsDefeated(const BtlMainStateA *state);
typedef char BtlMainReinforcementOffsets[
    offsetof(BtlMainStateA, reinforcement.secondaryId) == 0xF0 &&
    offsetof(BtlMainStateA, reinforcement.chance) == 0x148 &&
    offsetof(BtlMainStateA, reinforcement.id) == 0x14A &&
    offsetof(BtlMainStateA, reinforcement.alternateChance) == 0x14C &&
    offsetof(BtlMainStateA, reinforcement.alternateId) == 0x14E &&
    offsetof(BtlMainStateA, reinforcement.group) == 0x180 &&
    offsetof(BtlMainStateA, reinforcement.variant) == 0x184 &&
    offsetof(BtlMainStateA, reinforcementState.state) == 0x3030 &&
    offsetof(BtlMainStateA, turnCounts.sideTurns) == 0x45B9 &&
    sizeof(BtlMainStateA) == 0x4CF0 ? 1 : -1];




#ifdef __cplusplus
extern "C" {
#endif
/* Canonical declaration (matches the definition). */
bool FUN_004d87e4(void **holder);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
/* Canonical declaration (matches the definition). */
s32 btlFindEntryNonzeroRecordValue(u32 id);
#ifdef __cplusplus
}
#endif

extern "C" {
BattleRosterRecordA *btlFindMarkedReserveRecord(BtlMainStateA *state);
}


typedef char BtlMainSlotSkillOffsets[offsetof(BtlMainState, slotSkills.ids) == 0x8C &&
    offsetof(BtlMainState, slotSkills.count) == 0xB4 &&
    offsetof(BtlMainState, slotSelection.count) == 0x2F34 ? 1 : -1];

#endif

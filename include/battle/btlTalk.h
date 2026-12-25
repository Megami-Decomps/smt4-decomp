/* battle/btlTalk.cpp: negotiation. The talk itself (which question comes, what an answer does) is a script,
 * battle/talk/talk.bf; this module loads it with the demon's tone files, runs it and hands its result to the battle.
 * The commands the script calls are scrComm_Talk_* (battle/Talk/btlTalkCommand.cpp); docs/battle.md has more. */
#ifndef BATTLE_BTLTALK_H
#define BATTLE_BTLTALK_H

#include "common.h"
#include "battle/btlMain.h"
#include "battle/BtlUnitWork.h"
#include "script/ScriptVm.h"
#include <stddef.h>

/* Where the talk is (BtlTalk.step). */
enum BtlTalkStep {
    BTL_TALK_LOAD = 0,           /* request the script, the questions and the messages */
    BTL_TALK_START = 1,          /* wait for them, start the script */
    BTL_TALK_RUN = 2,            /* run it to its end, take over its result */
    BTL_TALK_CHANGE_TONE = 3,    /* wait for another tone's messages, then run on */
    BTL_TALK_FINISH = 4,         /* wait for the queued effects */
    BTL_TALK_DONE = 5
};

/* How the talk ended: the script's three values (scrComm_Talk_SetResult), applied by btlTalkApplyResult. */
enum BtlTalkOutcome {
    BTL_TALK_NORMAL = 1,         /* the battle goes on: BtlTalkEvent and BtlTalkTarget say how */
    BTL_TALK_ENEMIES_LEAVE = 2,  /* every enemy leaves */
    BTL_TALK_PARTY_ESCAPES = 3   /* the acting unit's action becomes an escape that always works */
};
enum BtlTalkEvent {
    BTL_TALK_EVENT_ENDED = 1,    /* costs one press turn */
    BTL_TALK_EVENT_BAD = 2,      /* costs two */
    BTL_TALK_EVENT_GOOD = 3,     /* costs half of one */
    BTL_TALK_EVENT_FAILED = 4,   /* costs all */
    BTL_TALK_EVENT_ACT_AGAIN = 7 /* costs none: the same unit acts again */
};
enum BtlTalkTarget {
    BTL_TALK_TARGET_LEAVES = 2   /* the demon talked to leaves the battle (after joining, too) */
};

/* The battle's flags for talks (IV: BtlMainState.battleMask; Apocalypse has the same bits as constants). */
#define BTL_STATE_ACT_AGAIN 0x80u           /* the acting unit keeps its turn */
#define BTL_STATE_OWN_DEMON 0x200u          /* the battle is a scene with a demon of the stock (FUN_003bef90) */
#define BTL_STATE_ENEMIES_LEAVE 0x400000u
#define BTL_STATE_TALK_HID_UI 0x20000000u
/* BtlUnit.flags: its talk let it act again. */
#define BTL_UNIT_FLAG_ACTS_AGAIN 4
/* BtlUnitData.actionKind: the unit flees. */
#define BTL_ACTION_ESCAPE 4
/* actionState.mode of the battle: no enemy stands any more. */
#define BTL_RESULT_ENEMIES_GONE 10

/* The talk's result, in the order the module keeps it. */
struct BtlTalkResult {
    /* 0x0 */ s32 outcome;       /* BtlTalkOutcome */
    /* 0x4 */ s32 event;         /* BtlTalkEvent */
    /* 0x8 */ s32 target;        /* BtlTalkTarget */
};

/* The talk's work block (Shin Megami Tensei IV). */
struct BtlTalk {
    /* 0x00 */ BtlMainState *battle;
    /* 0x04 */ BtlUnit *unit;           /* the party's unit that talks */
    /* 0x08 */ void *questionFile;      /* battle/talk/Tone%s.tbb, the tone's questions (BtlTalkQuestion) */
    /* 0x0C */ void *scriptFile;        /* battle/talk/talk.bf */
    /* 0x10 */ ScriptProcess *process;
    /* 0x14 */ void *messageFile;       /* battle/talk/TalkTone%s.mbm */
    /* 0x18 */ s32 step;                /* BtlTalkStep */
    /* 0x1C */ s32 mode;                /* always 0 */
    /* 0x20 */ s32 enemyId;             /* listed id of the enemy talked to */
    /* 0x24 */ u8 unk24[0xC];
    /* 0x30 */ s32 actionArg;           /* the argument of the action that opened the talk */
    /* 0x34 */ s32 usedQuestions[32];   /* -1: not asked yet (nothing ever sets another value) */
    /* 0xB4 */ u8 unkB4[4];
    /* 0xB8 */ BtlTalkResult result;
    /* 0xC4 */ s8 effectStep;           /* 0: the transition effect's files load, 1: its textures, 2: ready */
    /* 0xC5 */ u8 toneLoading;
    /* 0xC6 */ u8 unkC6[2];
    /* 0xC8 */ s32 tone;                /* the tone whose messages are loaded */
};

typedef char BtlTalkLayoutCheck[sizeof(BtlTalk) == 0xCC && offsetof(BtlTalk, enemyId) == 0x20 &&
    offsetof(BtlTalk, usedQuestions) == 0x34 && offsetof(BtlTalk, result) == 0xB8 &&
    offsetof(BtlTalk, tone) == 0xC8 ? 1 : -1];

/* The same in Apocalypse. */
struct BtlTalkA {
    /* 0x000 */ BtlMainStateA *battle;
    /* 0x004 */ BtlUnitA *unit;
    /* 0x008 */ void *questionFile;
    /* 0x00C */ void *scriptFile;
    /* 0x010 */ ScriptProcess *process;
    /* 0x014 */ void *messageFile;
    /* 0x018 */ s32 step;
    /* 0x01C */ s32 mode;
    /* 0x020 */ s32 enemyId;
    /* 0x024 */ u8 unk024[0xC];
    /* 0x030 */ s32 actionArg;
    /* 0x034 */ s32 usedQuestions[64];
    /* 0x134 */ u8 unk134[4];
    /* 0x138 */ BtlTalkResult result;
    /* 0x144 */ s8 effectStep;
    /* 0x145 */ u8 toneLoading;
    /* 0x146 */ u8 unk146[2];
    /* 0x148 */ s32 tone;
};

typedef char BtlTalkALayoutCheck[sizeof(BtlTalkA) == 0x14C && offsetof(BtlTalkA, usedQuestions) == 0x34 &&
    offsetof(BtlTalkA, result) == 0x138 && offsetof(BtlTalkA, tone) == 0x148 ? 1 : -1];

/* A demon's tone (NkmBaseRecord.talkTone) picks its questions and messages. A record can name another tone for the
 * questions alone (talkAlternate, Shin Megami Tensei IV only); this value means it does not. */
#define BTL_TALK_NO_ALTERNATE_TONE 99

/* One question of a tone's table, IV: 0x7C bytes. The script reads the values by number
 * (scrComm_Talk_GetQuestionValue); which one is the text and which an answer's effect is known to talk.bf alone. */
struct BtlTalkQuestion {
    /* 0x00 */ u16 values[4];
    /* 0x08 */ u16 groups[3][18];
    /* 0x74 */ s32 enabled;
    /* 0x78 */ s32 requiredFlag;        /* the game flag that unlocks the question, 0 for none */
};
typedef char BtlTalkQuestionLayoutCheck[sizeof(BtlTalkQuestion) == 0x7C &&
    offsetof(BtlTalkQuestion, enabled) == 0x74 ? 1 : -1];

/* Apocalypse: 0xF0 bytes; each of the three groups holds four bytes and three sets of values. */
struct BtlTalkQuestionSetA {
    /* 0x00 */ u16 values[5];
    /* 0x0A */ u8 smallValues[2];
    /* 0x0C */ u16 extraValues[2];
    /* 0x10 */ u32 words[2];
};
struct BtlTalkQuestionGroupA {
    /* 0x00 */ u8 flags[4];
    /* 0x04 */ BtlTalkQuestionSetA sets[3];
};
struct BtlTalkQuestionA {
    /* 0x00 */ u16 values[3];
    /* 0x06 */ u8 category;             /* the script asks for one category; 6 is 0 with twice the chance */
    /* 0x07 */ u8 unk07;
    /* 0x08 */ BtlTalkQuestionGroupA groups[3];
    /* 0xEC */ s16 enabled;
    /* 0xEE */ u16 requiredFlag;
};
#define BTL_TALK_CATEGORY_FREQUENT 6    /* asked as category 0, listed twice */
/* A set's values, in the script's numbering. */
#define BTL_TALK_QUESTION_SET_VALUES 11

typedef char BtlTalkQuestionALayoutCheck[sizeof(BtlTalkQuestionA) == 0xF0 && sizeof(BtlTalkQuestionSetA) == 0x18 &&
    offsetof(BtlTalkQuestionA, groups) == 8 && offsetof(BtlTalkQuestionA, enabled) == 0xEC ? 1 : -1];

#endif

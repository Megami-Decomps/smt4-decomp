/* battle/talk/TalkBaseData.tbb: the tables that the talk script, battle/talk/talk.bf, reads through scrComm_Talk_*.
 * The game's own code only looks the values up; what each table is for is written in the script. The names below say
 * no more than the code shows. */
#ifndef BATTLE_TALK_TALKBASEDATA_H
#define BATTLE_TALK_TALKBASEDATA_H

#include "common.h"

/* The sections of the file. No command reads 0 to 3. */
enum TalkBaseSection {
    TALK_SECTION_PAIRS = 4,             /* TalkPairRow: GetTable4First, GetTable4Second */
    TALK_SECTION_TRIPLES = 5,           /* TalkTripleRow: GetTable5Value */
    TALK_SECTION_CHOICES = 6,           /* TalkChoiceRow: up to four choices, 0 for none (RollTable6Choice) */
    TALK_SECTION_CHOICE_WEIGHTS = 7,    /* TalkChoiceRow: how likely each of them is */
    TALK_SECTION_CATEGORIES = 8,        /* TalkCategoryRow: PickTable8Entry */
    TALK_SECTION_SIX_VALUES = 9,        /* TalkSixValueRow: GetTable9Value */
    TALK_SECTION_PERCENTAGES_A = 10,    /* u16: the percentage of each outcome (RollTable10To12) */
    TALK_SECTION_PERCENTAGES_B = 11,
    TALK_SECTION_PERCENTAGES_C = 12,
    TALK_SECTION_STEPS = 13,            /* u16: GetTable13Value; a number past the end gives the last one */
    TALK_SECTION_SIX_VALUES_B = 14,     /* TalkSixValueRow: GetTable14Value */
    TALK_SECTION_VALUES = 15,           /* u16: GetTable15Value */
    TALK_SECTION_EXTRA_ITEMS = 16,      /* u16: chosen from together with the enemy's drops (PickDropOrTable16Item) */
    TALK_SECTION_RANDOM_ENTRIES = 17,   /* u16: PickTable17Entry */
    TALK_SECTION_RANDOM_ENTRIES_B = 18  /* Apocalypse only: the same command's other list */
};

struct TalkPairRow { u16 first; u16 second; };
struct TalkTripleRow { u16 values[3]; };
struct TalkChoiceRow { u16 values[4]; };
struct TalkCategoryRow { u16 id; u16 category; };
struct TalkSixValueRow { u16 values[6]; };

#endif

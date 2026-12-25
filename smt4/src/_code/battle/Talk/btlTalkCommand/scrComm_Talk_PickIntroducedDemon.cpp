/* NON_MATCHING: `introducedId`, its record and the introducer's are kept in other callee-saved registers. */
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "gamedata/GamePlayerData.h"
#include "gamedata/NkmBaseRecord.h"
#include "gamedata/NkmEnemyLookup.h"
#include "script/ScriptArgs.h"
#include "util/Random.h"

struct Table01Record;

extern "C" {

enum { DEMON_ID_MAX = 1200, LEVEL_SPAN_MIN = 10 };

u32 partyHasStoredDemon(u32 id);
Table01Record *dataTable01FindByIdWithAoc(u16 id);
s32 randBetween(s32 low, s32 high);

/* Script command: the demon that the one in argument 0, which the player has already, sends in its place. That is the
 * one its record names, when the hero's level allows it; else a random demon the player does not have, from half the
 * level (at least 10 below) up to the lower of the introducer's level and the hero's. -1 when there is none. */
u32 scrComm_Talk_PickIntroducedDemon(void)
{
    NkmEnemyRecord *introducer = nkmEnemyFindById((u16)scrGetArg(0));
    u16 introducedId = introducer->introducedId;
    NkmEnemyRecord *introduced = nkmEnemyFindById(introducedId);
    nkmBaseGetRecord(introducedId);
    if (introducedId && introduced && (introduced->flags & NKM_ENEMY_INTRODUCED) &&
        gameGetPlayerData()->level >= introduced->level && !partyHasStoredDemon(introducedId)) {
        scrSetResult(introducedId);
    } else {
        asdDebugTrace("c:\\SMT4\\XRD686\\sdds4\\Patch\\battle\\Talk\\btlTalkCommand.cpp", 0x387);
        s16 *candidates = (s16 *)asdMemAlloc(0x100, 0x100, 0, (DEMON_ID_MAX + 1) * sizeof(s16), 1);
        u16 count = 0;
        u32 heroLevel = gameGetPlayerData()->level;
        s32 high = introducer->level;
        if (heroLevel <= (u32)high) {
            high = gameGetPlayerData()->level;
        }
        s32 span = high / 2;
        if (span < LEVEL_SPAN_MIN) {
            span = LEVEL_SPAN_MIN;
        }
        s16 low = high - span;
        if (randBetween(low, high) <= 0) {
            scrSetResult(-1);
        } else {
            if (low <= 0) {
                low = 1;
            }
            for (u32 id = 1; id <= DEMON_ID_MAX; ++id) {
                NkmBaseRecord *demon = nkmBaseGetRecord((u16)id);
                NkmEnemyRecord *record = nkmEnemyFindById((u16)id);
                if (demon->level >= low && demon->level <= high &&
                    (record->flags & NKM_ENEMY_INTRODUCED) && !partyHasStoredDemon(demon->id)) {
                    dataTable01FindByIdWithAoc(demon->id);
                    candidates[count++] = (s16)demon->id;
                }
            }
            if (count) {
                scrSetResult(candidates[(s16)randNextInRange((u16)(count - 1))]);
            } else {
                scrSetResult(-1);
            }
        }
        asdMemFree(candidates);
    }
    return 1;
}

} /* extern "C" */

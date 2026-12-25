/* NON_MATCHING: `introducedId`, its record and the introducer's are kept in other callee-saved registers. */
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "gamedata/GameDataAccess.h"
#include "gamedata/GamePlayerData.h"
#include "gamedata/NkmBaseRecordA.h"
#include "gamedata/NkmEnemyLookup.h"
#include "script/ScriptArgs.h"
#include "util/Random.h"

struct Table01Record;

extern "C" {

enum { DEMON_ID_MAX = 1200, LEVEL_SPAN_MIN = 10 };

void dataTable01GetRecordWithAocOverride(u16 id);
s32 randBetween(s32 low, s32 high);

/* Script command: the demon that the one in argument 0, which the player has already, sends in its place. That is the
 * one its record names, when the hero's level allows it; else a random demon the player does not have, from half the
 * level (at least 10 below) up to the lower of the introducer's level and the hero's. -1 when there is none. */
u32 scrComm_Talk_PickIntroducedDemon(void)
{
    const NkmEnemyRecordA *introducer = nkmEnemyFindById((u16)scrGetArg(0));
    u16 introducedId = introducer->introducedId;
    const NkmEnemyRecordA *introduced = nkmEnemyFindById(introducedId);
    nkmBaseGetRecord(introducedId);
    if (introducedId && introduced && (introduced->flags & NKM_ENEMY_A_INTRODUCED) &&
        gameGetPlayerData()->level >= (introduced->level & 0x7fffU) && !gameStockContainsEntry(introducedId)) {
        scrSetResult(introducedId);
    } else {
        asdDebugTrace("c:\\SMT4F\\SMT4F\\sdds4\\program\\battle\\Talk\\btlTalkCommand.cpp", 1054);
        s16 *candidates = (s16 *)asdMemoryAllocTracked(0x100, 0x100, 0, (DEMON_ID_MAX + 1) * sizeof(s16), 1);
        u16 count = 0;
        const PlayerDataA *player = gameGetPlayerData();
        u16 level = introducer->level & 0x7fff;
        if (player->level <= level)
            level = gameGetPlayerData()->level;
        s32 high = (s16)level;
        s32 span = high / 2;
        if (span < LEVEL_SPAN_MIN)
            span = LEVEL_SPAN_MIN;
        s32 low = (s16)(high - span);
        if (randBetween(low, high) <= 0) {
            scrSetResult(-1);
        } else {
            low = low <= 0 ? 1 : low;
            for (u32 id = 1; id <= DEMON_ID_MAX; ++id) {
                const NkmBaseRecordA *demon = nkmBaseGetRecord((u16)id);
                const NkmEnemyRecordA *record = nkmEnemyFindById((u16)id);
                if (low <= demon->level && demon->level <= high && (record->flags & NKM_ENEMY_A_INTRODUCED) &&
                    !gameStockContainsEntry(demon->id)) {
                    dataTable01GetRecordWithAocOverride(demon->id);
                    candidates[count++] = demon->id;
                }
            }
            if (count)
                scrSetResult(candidates[(s16)randRange((u16)(count - 1))]);
            else
                scrSetResult(-1);
        }
        asdMemFree(candidates);
    }
    return 1;
}

} /* extern "C" */

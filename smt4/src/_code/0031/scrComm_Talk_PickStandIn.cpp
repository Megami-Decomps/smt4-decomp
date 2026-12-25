#include "battle/BtlMainAccess.h"
#include "AsdSDK/AsdMemUtil.h"
#include "script/ScriptArgs.h"
#include "code/Code0024_Smt4.h"
#include "battle/BtlGlobals.h"
#include "gamedata/NkmEnemyRecord.h"
#include "util/Random.h"

extern "C" {

/* Script command: another enemy of the battle that may join in the place of the one talked to: standing, no stronger,
 * a different demon, one the player does not have. Returns the listed id of a random one, -1 when there is none. */
u32 scrComm_Talk_PickStandIn(void)
{
    BtlEntry *candidates[BTL_ENTRY_COUNT];
    BtlEntry *talker;
    u8 count;
    int i;

    talker = btlMainFindEntryByListedId(btlGetMainState(), btlGetMainState()->talkResult.enemyId);
    memClear(candidates, sizeof(candidates));
    count = 0;
    i = 0;
    do {
        BtlEntry *entry = &btlGetMainState()->entries[i];
        u32 flags = entry->flags;

        if ((flags & BTL_ENTRY_FLAG_ACTIVE) != 0 && (flags & BTL_ENTRY_FLAG_BLOCKED) == 0 &&
            (flags & BTL_ENTRY_FLAG_ENEMY) != 0 && entry->selectionIndex != talker->selectionIndex &&
            entry->data.level <= talker->data.level && partyHasStoredDemon(entry->data.id) == 0 &&
            entry->data.detail != NULL && (entry->data.detail->flags & NKM_ENEMY_STANDS_IN) != 0 &&
            talker->data.id != entry->data.id) {
            candidates[count] = entry;
            count++;
        }
        i++;
    } while (i < BTL_ENTRY_COUNT);
    if (count == 0) {
        scrSetResult(-1);
    } else {
        scrSetResult(candidates[randNextInRange((count - 1) & 0xffff)]->ids[0]);
    }
    return 1;
}

} /* extern "C" */

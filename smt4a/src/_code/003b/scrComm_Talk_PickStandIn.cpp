#include "code/Code002a_Smt4a.h"
#include "util/Random.h"
#include "script/ScriptArgs.h"
#include "battle/BattleEventStatesA.h"
#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "gamedata/GameDataAccess.h"
#include "gamedata/NkmEnemyRecord.h"
#include "battle/BtlGlobals.h"
#include "battle/BattleMessageMasks.h"

extern "C" {
extern BattleMessageFlagMasks g_btlMessageFlagMasks;

enum { LISTED_COUNT = 109 };

/* Script command: another enemy of the battle that may join in the place of the one talked to: standing, no stronger,
 * a different demon, one the player does not have. Returns the listed id of a random one, -1 when there is none. When
 * the demon talked to is in the compendium already, only one try in ten looks for one at all. */
u32 scrComm_Talk_PickStandIn(void)
{
    s16 enemyId = btlGetMainState()->talkResult.enemyId;
    BtlCombatantEntryA *talker = btlMainFindEntryByListedId(btlGetMainState(), enemyId);
    BtlCombatantEntryA *candidates[LISTED_COUNT];
    u32 registered = 0;
    do {
        sysMemClear(candidates, sizeof(candidates));
        u8 count = 0;
        if (registered == 1 && randRange(99) < 90) {
            scrSetResult(-1);
        } else {
            for (s32 slot = 0; slot < LISTED_COUNT; ++slot) {
                BtlCombatantEntryA *entry = &btlGetMainState()->entries[slot];
                u64 flags = entry->flags;
                if ((flags & g_btlMessageFlagMasks.entryPresent) && !(flags & g_btlMessageFlagMasks.entryDown) &&
                        (flags & g_btlMessageFlagMasks.entryEnemy) &&
                        entry->selectionIndex != talker->selectionIndex &&
                        entry->data.level <= talker->data.level) {
                    if (!gameStockContainsEntry(entry->data.id) && entry->data.candidate &&
                            (entry->data.candidate->flags & NKM_ENEMY_A_STANDS_IN) &&
                            talker->data.id != entry->data.id) {
                        if (registered == 0) {
                            if (compendiumEntryIsRegistered(talker->data.id))
                                continue;
                        } else if (!compendiumEntryIsRegistered(talker->data.id)) {
                            continue;
                        }
                        candidates[count++] = entry;
                    }
                }
            }
            if (count == 0) {
                if (registered)
                    break;
                registered = 1;
                continue;
            }
            scrSetResult(candidates[randRange((u16)(count - 1))]->ids[0]);
        }
        return 1;
    } while (true);
    scrSetResult(-1);
    return 1;
}
} /* extern "C" */

/* NON_MATCHING: retail loads two of the masks of the search again for each entry; this build keeps them in registers,
 * which moves every other one. */
#include "common.h"
#include "mapnavi/naviMain.h"
#include "gamedata/NkmEnemyLookup.h"
#include "gamedata/GameDataAccess.h"
#include "gamedata/GamePlayerData.h"
#include "gamedata/GameSaveDataA.h"
#include "gamedata/SaveSlotTable.h"
#include "battle/btlMain.h"
#include "battle/BtlEntryA.h"
#include "battle/BtlMainMasks.h"
#include "util/Random.h"

enum {
    FIRST_ENEMY_SLOT = 4,
    END_ENEMY_SLOT = 54,
    BATTLES_BETWEEN_RECRUITS = 5,
    GAME_FLAG_NO_RECRUITS = 0x416,
    APP_RECRUITS_EASIER = 0x3E,     /* the app that makes the last enemy likelier to ask */
    STATUS_NOT_RECRUITED = 0x80     /* BtlUnitDataA.statusFlags */
};

extern "C" {

s32 gameFlagIsSet(s32 flag);
s32 gameSlotTableFindFree(void);    /* how many demons the player owns: the first free slot of the stock */
s32 gameDataFlagTestBit(s32 bit);

static __inline const GameSaveBodyA *saveBody(void)
{
    return reinterpret_cast<const GameSaveBodyA *>(gameDataBlocksGetSaveData());
}

/* The chance by level: 5% plus half of what the hero's level is above the enemy's, from 0 to `highest`. */
static __inline s32 recruitLevelChance(s32 highest, const NkmEnemyRecordA *record)
{
    s32 chance = ((s32)gameGetPlayerData()->level - (s32)(record->level & 0x7FFF)) / 2 + 5;
    if (chance < 0)
        return 0;
    if (chance >= highest + 1)
        return highest;
    return chance;
}

/* The first enemy that stands (btlFindFirstEnemy, inlined). */
static __inline BtlCombatantEntryA *findLastEnemy(BtlMainStateA *state)
{
    for (s32 slot = FIRST_ENEMY_SLOT; slot < END_ENEMY_SLOT; ++slot) {
        BtlCombatantEntryA *entry = &state->entries[slot];
        if ((entry->flags & g_btlMainMasks.entryPresent) != 0 && (entry->flags & g_btlMainMasks.entryDown) == 0 &&
            (entry->flags & g_btlMainMasks.entryEnemy) != 0) {
            return entry;
        }
    }
    return NULL;
}

/* Whether the last enemy of the battle asks to join. Rolls once for each enemy, when it is nearly beaten; the rules
 * are in docs/battle.md. */
u32 battleTryRecruitEnemy(BtlMainStateA *state)
{
    if (playerHasFlagBit(1) != 0) {
        return 0;
    }
    if ((state->stateFlags64.bits & g_btlMainMasks.state18) != 0) {
        return 0;
    }
    if (saveBody()->battlesSinceRecruit <= BATTLES_BETWEEN_RECRUITS &&
        (g_btlMainMasks.markerAlwaysRecruit & state->markerMasks.bits) == 0) {
        return 0;
    }
    if (gameFlagIsSet(GAME_FLAG_NO_RECRUITS) != 0 &&
        (g_btlMainMasks.markerAlwaysRecruit & state->markerMasks.bits) == 0) {
        return 0;
    }
    if (state->entryCounts.present > 1 || state->entryCounts.present == 0) {
        return 0;
    }
    BtlCombatantEntryA *enemy = findLastEnemy(state);
    if (enemy == NULL) {
        return 0;
    }
    NkmEnemyRecordA *record = nkmEnemyFindById(enemy->data.id);
    if ((record->flags & NKM_ENEMY_A_NOT_RECRUITED) != 0) {
        return 0;
    }
    if ((g_btlMainMasks.entryRecruited & enemy->flags) != 0 ||
        (enemy->flags & g_btlMainMasks.entryRecruitRolled) != 0) {
        return 0;
    }
    if ((enemy->data.statusFlags & STATUS_NOT_RECRUITED) != 0) {
        return 0;
    }
    if ((g_btlMainMasks.markerAlwaysRecruit & state->markerMasks.bits) == 0) {
        s32 hpPercent = enemy->data.hp * 100 / enemy->data.maxHp;
        s32 hpLimit = 15;
        if (gameDataFlagTestBit(APP_RECRUITS_EASIER) != 0) {
            hpLimit = 25;
        }
        if (hpPercent >= hpLimit) {
            return 0;
        }
        enemy->flags |= g_btlMainMasks.entryRecruitRolled;

        u8 capacity = gameGetSlotTable()->count;
        s32 owned = gameSlotTableFindFree();
        s32 chance;
        if (owned < 4) {
            chance = 15;
        } else if (owned == 4) {
            chance = 25;
        } else if (owned == 5) {
            chance = 20;
        } else if (owned == 6) {
            chance = 15;
        } else if (capacity - owned >= 3) {
            chance = recruitLevelChance(15, record);
        } else {
            chance = recruitLevelChance(10, record);
        }
        if (gameDataFlagTestBit(APP_RECRUITS_EASIER) != 0) {
            chance += 20;
        }
        if ((s32)lcgRandomRange(99) > chance) {
            return 0;
        }
    } else {
        enemy->flags |= g_btlMainMasks.entryRecruitRolled;
    }
    enemy->flags |= g_btlMainMasks.entryRecruited;
    return 1;
}

} /* extern "C" */

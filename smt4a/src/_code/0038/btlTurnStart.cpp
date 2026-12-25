/* NON_MATCHING: does what retail does (tests/behaviour); retail walks the entries with their masks spilled to the stack,
 * and the flag tests use other registers. */
#include "battle/BtlActionResolve.h"
#include "battle/BtlEntryLookup.h"
#include "battle/BtlMainMasks.h"
#include "battle/BtlScriptUnitFlags.h"
#include "battle/BtlTurns.h"
#include "battle/BtlUiGlobal.h"
#include "battle/BtlUiOpening.h"
#include "battle/btlDebug.h"
#include "gamedata/GameDataAccess_VariantE.h"
#include "gamedata/GameDataAccess.h"
#include "gamedata/GameDataAccess_Smt4a.h"
#include "gamedata/GameFlags.h"
#include "shard/Shard0035.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "shard/W6_W6Match3_FormatBuffer.h"
#include "util/Random.h"
#include <string.h>

/* The most press turns each side starts with. */
#define PARTY_PRESS_TURN_LIMIT 8
#define ENEMY_PRESS_TURN_LIMIT 6

#define GAME_FLAG_FULL_PRESS_TURNS 0x590 /* the party's next turn has eight icons */

/* The entries of a side: 0 to 3 the party, 4 to 53 the enemies. */
struct SideRange {
    s32 first;
    s32 end;
};

extern "C" {

extern const u32 DAT_00528624[2];
void FUN_004a9c84(BtlUiA *ui);
void itemEffectPlay(s32 item);
void FUN_003f0070(BtlMainStateExtA *battle);
u32 FUN_003e4978(void);
ReflectAction *btlReflectCreateKind44(s32 id, u32 options, u32 first, u32 second);

static __inline SideRange actingSide(const BtlMainStateExtA *battle)
{
    SideRange side;
    if (battle->stateFlags64.bits & g_btlMainMasks.enemyTurn) {
        side.first = 4;
        side.end = side.first + 50;
    } else {
        side.first = 0;
        side.end = side.first + 4;
    }
    return side;
}

/* Works out how many press turns the acting side has: one for each standing member of the party, what its record says
 * for each enemy. */
static __inline void countPressTurns(BtlMainStateExtA *battle)
{
    SideRange side = actingSide(battle);
    battle->pressTurns.solid = 0;
    for (s32 i = side.first; i < side.end; i++) {
        BtlCombatantEntryA *entry = &battle->entries[i];
        if (!btlEntryStands(entry))
            continue;
        if ((entry->flags & g_btlMainMasks.entryHero) || (entry->flags & g_btlMainMasks.entryDemon))
            battle->pressTurns.solid++;
        else
            battle->pressTurns.solid += entry->data.candidate != NULL ? entry->data.candidate->pressTurns : 0;
    }

    if (!(battle->stateFlags64.bits & g_btlMainMasks.enemyTurn) &&
        !(battle->stateFlags64.bits & g_btlMainMasks.defeatSuppressed)) {
        battle->pressTurns.solid += battle->bonusPressTurns;
        if (battle->pressTurns.solid > PARTY_PRESS_TURN_LIMIT)
            battle->pressTurns.solid = PARTY_PRESS_TURN_LIMIT;
        if (gameFlagIsSet(GAME_FLAG_FULL_PRESS_TURNS)) {
            battle->pressTurns.solid = PARTY_PRESS_TURN_LIMIT;
            gameFlagSetValue(GAME_FLAG_FULL_PRESS_TURNS, 0, 1);
        }
    }
    if (gameProgressIsAdvanced() && battle->activity.currentAction >= 0 &&
        (battle->stateFlags64.bits & g_btlMainMasks.enemyTurn)) {
        battle->pressTurns.solid += static_cast<s32>(gameDataGetTableValue()) / 2;
        if (battle->pressTurns.solid >= ENEMY_PRESS_TURN_LIMIT)
            battle->pressTurns.solid = ENEMY_PRESS_TURN_LIMIT;
    }

    s16 count = battle->pressTurns.solid;
    battle->pressTurns.total = count;
    battle->pressTurns.shownSolid = count;
    battle->pressTurns.shownTotal = count;
    battle->pressTurns.startSolid = count;
    battle->pressTurns.startTotal = count;
}

static __inline void countDown(s32 id, s32 stat)
{
    if (btlFindEntryValue(id, stat) > 0)
        btlAdjustPropertyClamped(id, stat, -1, 0);
}

/* Ends what lasts until the side's next turn. */
static __inline void clearTurnEffects(BtlMainStateExtA *battle)
{
    SideRange side = actingSide(battle);
    for (s32 i = side.first; i < side.end; i++) {
        btlSlotSetStoreValue(i, 20, 0);
        btlSlotSetStoreValue(i, 21, 0);
        btlSlotSetStoreValue(i, 24, 0);
        btlSlotSetStoreValue(i, 25, 0);
        btlSlotSetStoreValue(i, 39, 0);
        btlSlotSetStoreValue(i, 40, 0);
        btlSlotSetStoreValue(i, 41, 0);
        countDown(i, 36);
        countDown(i, 37);
        BtlCombatantEntryA *entry = btlMainFindEntryByListedId(battle, i);
        if (entry != NULL) {
            memset(entry->data.slotNeutralized, 0, sizeof(entry->data.slotNeutralized));
            entry->flags &= ~g_btlMainMasks.entry39;
        }
    }

    for (s32 i = 0; i < 128; i++) {
        BtlScriptStatusRecordA *record = &battle->history.records[i];
        if (record->unitId == 0 || record->flags == 0)
            continue;
        bool ofSide;
        if (battle->stateFlags64.bits & g_btlMainMasks.enemyTurn)
            ofSide = (record->flags & g_btlMainMasks.entryEnemy) != 0;
        else
            ofSide = (record->flags & g_btlMainMasks.entryHero) || (record->flags & g_btlMainMasks.entryDemon);
        if (ofSide)
            record->turnStatus = 0;
    }

    for (s32 i = side.first; i < side.end; i++) {
        BtlCombatantEntryA *entry = &battle->entries[i];
        if (btlEntryStands(entry) && entry->ids[0] >= 0)
            countDown(entry->ids[0], 13);
    }
}

/* Whether a standing combatant holds an order of its own. */
static __inline bool hasFixedOrder(const BtlMainStateExtA *battle)
{
    for (s32 i = 0; i < 109; i++) {
        const BtlCombatantEntryA *entry = &battle->entries[i];
        if (btlEntryStands(entry) && entry->data.actionList.queryValue != 0)
            return true;
    }
    return false;
}

/* Starts a side's turn: counts its press turns, ends the effects that last until now, decides whether the guest cuts
 * in, and sets the turn order. */
void btlTurnStart(BtlMainStateExtA *battle)
{
    const s32 blinking = 0;
    countPressTurns(battle);
    clearTurnEffects(battle);

    battle->commandFilter.mode = 0;
    if (hasFixedOrder(battle))
        battle->stateFlags64.bits |= g_btlMainMasks.fixedOrder;
    else
        battle->stateFlags64.bits &= ~g_btlMainMasks.fixedOrder;
    if (!(battle->stateFlags64.bits & g_btlMainMasks.fixedOrder)) {
        if (!(battle->stateFlags64.bits & g_btlMainMasks.keepCutIn))
            btlRollGuestCutIn(battle);
        battle->stateFlags64.bits &= ~g_btlMainMasks.keepCutIn;
    }
    if (battle->stateFlags64.bits & g_btlMainMasks.orderReady)
        battle->stateFlags64.bits &= ~g_btlMainMasks.orderReady;
    else
        btlAiBuildTurnOrder(battle);

    bool enemyTurn = (battle->stateFlags64.bits & g_btlMainMasks.enemyTurn) != 0;
    bool ambush = (battle->stateFlags64.bits & g_btlMainMasks.ambush) && battle->turnCounts.rounds == 0;
    bool uiOpened = (battle->stateFlags64.bits & g_btlMainMasks.uiOpened) != 0;
    btlUiStartTurn((u32)g_btlUiBlock, enemyTurn, battle->pressTurns.solid + blinking, blinking, ambush, uiOpened);
    battle->stateFlags64.bits |= g_btlMainMasks.uiOpened;
    if ((battle->stateFlags64.bits & g_btlMainMasks.state14) && !enemyTurn) {
        battle->stateFlags64.bits &= ~g_btlMainMasks.state14;
        battle->stateFlags64.bits |= g_btlMainMasks.state15;
        FUN_004a9c84(g_btlUiBlock);
    }

    /* The command menu's locked entry comes back, with one of two effects. */
    if (FUN_002e2b38() && !btlScriptUnitHasFlagsInline() &&
        !(battle->stateFlags64.bits & g_btlMainMasks.enemyTurn) &&
        !(battle->stateFlags64.bits & g_btlMainMasks.guestTurn) && flagSelectVariant() == 1 &&
        battle->commandFilter.availabilityOverride == 2 && battle->commandFilter.overrideTurns == 1) {
        u32 effects[2] = {DAT_00528624[0], DAT_00528624[1]};
        u32 effect = effects[randRange(1)];
        btlReflectCreateKind44(0, 0, 0xBB, effect);
        itemEffectPlay(effect);
        battle->commandFilter.availabilityOverride = 1;
        battle->commandFilter.overrideTurns = 0;
    }

    battle->unk4D60 = 0;
    if (!btlScriptUnitHasFlagsInline() && !(battle->stateFlags64.bits & g_btlMainMasks.enemyTurn) &&
        !(battle->stateFlags64.bits & g_btlMainMasks.guestTurn) &&
        !(battle->stateFlags64.bits & g_btlMainMasks.defeatSuppressed) &&
        !(battle->stateFlags64.bits & g_btlMainMasks.state9) && FUN_003e48bc() && FUN_003e4978() &&
        battle->guestPresent)
        FUN_003f0070(battle);
    battle->stateFlags64.bits &= ~g_btlMainMasks.state40;
}

} /* extern "C" */

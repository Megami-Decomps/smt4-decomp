/* NON_MATCHING: does what retail does (tests/behaviour); retail shares the tails that request a main state and keeps
 * the masks in other registers. */
#include "battle/BtlActionResolve.h"
#include "battle/BtlMainMasks.h"
#include "battle/BtlScriptUnitFlags.h"
#include "battle/BtlStatusFlags.h"
#include "battle/BtlTurns.h"
#include "battle/BtlUiGlobal.h"
#include "battle/btlDebug.h"
#include "battle/btlPartnerAttack.h"
#include "bible/bibleAnalyze.h"
#include "code/Code0019.h"
#include "code/Code004a.h"
#include "code/Code004c_Smt4a.h"
#include "gamedata/GameDataAccess_VariantE.h"
#include "gamedata/SaveSlotTable.h"
#include "gamedata/SkillDataLookup.h"
#include "kernel/jyoucyuGetTableEntry.h"

/* Main states a turn's end leads to. */
#define STATE_WAIT 9
#define STATE_NEXT_ACTION 12
#define STATE_GUEST_TURN 14
#define STATE_PARTNER_ATTACK 15
#define STATE_PARTNER_ATTACK_END 17
#define STATE_SLOT_TIMER 21

#define PARTNER_ATTACK_LAST_STEP 2
#define EVENT_TALK_FAILED 4

/* The combatant counter of the turns its smirk has lasted. */
#define STAT_SMIRK_TURNS 34

extern "C" {

extern BtlPartnerAttackA *g_btlPartnerAttack;
bool btlHasFilteredCommand(const BtlMainStateA *battle);
void btlUiIdsRefresh(BtlUiA *ui);
u32 FUN_003e4978(void);
u32 btlRollAilment(u32 id, s32 kind);
/* Queues the end of the states in `mask` (battle/BtlStatusFlags.h). */
u32 FUN_004fcffc(s32 actor, u32 options, BattleRosterRecordA *target, u32 mask);

static __inline bool stateIs(const BtlMainStateExtA *battle, u64 mask)
{
    return (battle->stateFlags64.bits & mask) != 0;
}

/* Whether a guest's or partners' action is under way instead of a side's turn. */
static __inline bool isExtraTurn(const BtlMainStateExtA *battle)
{
    return stateIs(battle, g_btlMainMasks.partnerAttack) || stateIs(battle, g_btlMainMasks.guestSkill) ||
           stateIs(battle, g_btlMainMasks.guestCutIn);
}

static __inline bool isEnemy(const BtlCombatantEntryA *entry)
{
    return (entry->flags & g_btlMainMasks.entryEnemy) != 0;
}

static __inline u32 rollRecovery(const BtlCombatantEntryA *entry, s32 id, s32 ailment)
{
    if ((entry->data.statusFlags & (1 << ailment)) != 0 && btlRollAilment(id, ailment) != 0)
        return 1 << ailment;
    return 0;
}

static __inline void countAilmentTurn(const BtlCombatantEntryA *entry, s32 id, s32 ailment, s32 stat)
{
    if ((entry->data.statusFlags & (1 << ailment)) != 0)
        btlAdjustPropertyClamped(id, stat, 1, 0);
    else
        btlSlotSetStoreValue(id, stat, btlGetStatMinimum(stat));
}

/* A smirk is counted and may end at the end of both sides' turns, for everyone. */
static __inline void endSmirkTurn(BtlMainStateExtA *battle)
{
    if (stateIs(battle, g_btlMainMasks.guestTurn) || isExtraTurn(battle))
        return;
    for (s32 i = 0; i < 109; i++) {
        BtlCombatantEntryA *entry = &battle->entries[i];
        if (!btlEntryStands(entry))
            continue;
        if ((entry->data.statusFlags & BTL_STATUS_SMIRK) != 0) {
            btlAdjustPropertyClamped(entry->ids[0], STAT_SMIRK_TURNS, 1, 0);
            if (btlRollAilment(i, 4) != 0)
                FUN_004fcffc(0, 0, &battle->roster[entry->ids[0]], BTL_STATUS_SMIRK);
        } else {
            btlSlotSetStoreValue(entry->ids[0], STAT_SMIRK_TURNS, btlGetStatMinimum(STAT_SMIRK_TURNS));
        }
    }
}

/* The ending side's combatants may recover from their ailments. */
static __inline void rollRecoveries(BtlMainStateExtA *battle)
{
    for (s32 i = 0; i < 109; i++) {
        BtlCombatantEntryA *entry = &battle->entries[i];
        if (!btlEntryStands(entry))
            continue;
        if (stateIs(battle, g_btlMainMasks.enemyTurn)) {
            if (!isEnemy(entry))
                continue;
        } else if (isEnemy(entry) || stateIs(battle, g_btlMainMasks.guestTurn) || isExtraTurn(battle)) {
            continue;
        }
        u32 recovered = rollRecovery(entry, i, 7);
        recovered |= rollRecovery(entry, i, 6);
        recovered |= rollRecovery(entry, i, 8);
        recovered |= rollRecovery(entry, i, 3);
        recovered |= rollRecovery(entry, i, 11);
        recovered |= rollRecovery(entry, i, 13);
        if (recovered != 0 && entry->ids[0] >= 0)
            FUN_004fcffc(0, 0, &battle->roster[entry->ids[0]], recovered);
    }
}

/* Counts a turn for each ailment the ending side's combatants still have; the others start over. */
static __inline void countAilmentTurns(BtlMainStateExtA *battle)
{
    if (isExtraTurn(battle))
        return;
    for (s32 i = 0; i < 109; i++) {
        BtlCombatantEntryA *entry = &battle->entries[i];
        if (!btlEntryStands(entry))
            continue;
        if (stateIs(battle, g_btlMainMasks.enemyTurn)) {
            if (!isEnemy(entry))
                continue;
        } else if (isEnemy(entry) || stateIs(battle, g_btlMainMasks.guestTurn)) {
            continue;
        }
        s32 id = entry->ids[0];
        countAilmentTurn(entry, id, 7, 27);
        countAilmentTurn(entry, id, 6, 28);
        countAilmentTurn(entry, id, 8, 29);
        countAilmentTurn(entry, id, 3, 30);
        countAilmentTurn(entry, id, 11, 31);
        countAilmentTurn(entry, id, 12, 32);
        countAilmentTurn(entry, id, 13, 33);
    }
}

/* Whether the guest answers the enemies' turn with a skill. */
static __inline bool guestAnswers(BtlMainStateExtA *battle)
{
    if (stateIs(battle, g_btlMainMasks.guestTurn) || stateIs(battle, g_btlMainMasks.partnerAttack) ||
        !stateIs(battle, g_btlMainMasks.enemyTurn))
        return false;
    if (battle->pressTurns.shownSolid != 0 || battle->pressTurns.shownTotal != 0 ||
        stateIs(battle, g_btlMainMasks.guestSkill))
        return false;
    BtlCombatantEntryA *guest = btlFindFirstEntryMatchingCategoryAndRequiredMask(battle);
    if (guest == NULL)
        return false;
    s32 skill = btlSelectSourceTriggeredSkill(guest->ids[0], 1);
    if (skill == 0 || skillDataFindById(skill) == NULL)
        return false;
    battle->stateFlags64.bits |= g_btlMainMasks.guestSkill;
    return skill > 0;
}

/* Shows the guest whose turn starts. Returns false while the script unit holds the battle. */
static __inline bool showGuest(BtlMainStateExtA *battle)
{
    BtlCombatantEntryA *guest = btlFindFirstEntryMatchingCategoryAndRequiredMask(battle);
    battle->selectedSlot = reinterpret_cast<PartySlotA *>(guest->data.specialRecord);
    FUN_004abba8(g_btlUiBlock, btlScriptUnitHasFlagsInline() ^ 1);
    if (btlScriptUnitHasFlagsInline())
        return false;
    jyoucyuGetTableEntry(1);
    return true;
}

/* Ends a side's turn once its press turns are used up. Until then the next combatant in the order acts. After the
 * party's turn the partners' joint attack or the guest may follow before the enemies' turn starts. */
void btlTurnEnd(BtlMainStateExtA *battle)
{
    if (btlHasFilteredCommand(battle)) {
        btlRequestState(STATE_NEXT_ACTION);
        return;
    }
    battle->pendingCommands.count = 0;
    for (s32 i = 0; i < 109; i++) {
        BtlCombatantEntryA *entry = &battle->entries[i];
        if (btlEntryStands(entry))
            btlSlotSetStoreValue(entry->selectionIndex, 44, 0);
    }
    if (battle->turnEnd.waitCount > 0) {
        btlRequestState(STATE_WAIT);
        return;
    }

    if (!stateIs(battle, g_btlMainMasks.guestCutIn) &&
        (battle->pressTurns.shownSolid > 0 || battle->pressTurns.shownTotal > 0)) {
        if (!(battle->markerMasks.bits & g_btlMainMasks.markerHoldOrder) &&
            !stateIs(battle, g_btlMainMasks.actAgain) && !stateIs(battle, g_btlMainMasks.orderAdvanced))
            btlTurnOrderAdvance(battle);
        btlUiIdsRefresh(g_btlUiBlock);
        battle->stateFlags64.bits &= ~g_btlMainMasks.actAgain;
        battle->stateFlags64.bits &= ~g_btlMainMasks.orderAdvanced;
        btlRequestState(STATE_NEXT_ACTION);
        return;
    }

    if (guestAnswers(battle)) {
        showGuest(battle);
        btlRequestState(STATE_GUEST_TURN);
        return;
    }

    endSmirkTurn(battle);
    rollRecoveries(battle);
    countAilmentTurns(battle);

    if (stateIs(battle, g_btlMainMasks.defeatSuppressed)) {
        btlPassTurn(battle);
        return;
    }
    if (!battle->guestPresent) {
        if (!stateIs(battle, g_btlMainMasks.enemyTurn) && saveSlotFindSelected() != NULL &&
            battle->selectedSlotTurns >= 0 && --battle->selectedSlotTurns == 0) {
            btlRequestState(STATE_SLOT_TIMER);
            return;
        }
        btlPassTurn(battle);
        return;
    }
    if ((battle->markerMasks.bits & g_btlMainMasks.markerNoGuestTurn) != 0 || stateIs(battle, g_btlMainMasks.guestCutIn)) {
        btlPassTurn(battle);
        return;
    }
    if (btlFindFirstEntryMatchingCategoryAndRequiredMask(battle) == NULL) {
        battle->guestPresent = 0;
        btlPassTurn(battle);
        return;
    }
    if (stateIs(battle, g_btlMainMasks.enemyTurn) || stateIs(battle, g_btlMainMasks.state13) ||
        battle->commandEvent.event == EVENT_TALK_FAILED) {
        btlPassTurn(battle);
        return;
    }

    /* The partners' joint attack, in three steps. */
    if (stateIs(battle, g_btlMainMasks.partnerAttack)) {
        if (g_btlPartnerAttack->state != PARTNER_ATTACK_LAST_STEP) {
            g_btlPartnerAttack->state++;
            btlRequestState(STATE_PARTNER_ATTACK);
        } else {
            btlRequestState(STATE_PARTNER_ATTACK_END);
        }
        return;
    }
    if (!stateIs(battle, g_btlMainMasks.state38) && !stateIs(battle, g_btlMainMasks.state37) &&
        !stateIs(battle, g_btlMainMasks.state48) && FUN_003e48bc() && FUN_003e4978()) {
        g_btlPartnerAttack->state = 0;
        battle->stateFlags64.bits |= g_btlMainMasks.guestTurn;
        btlRequestState(STATE_PARTNER_ATTACK);
        return;
    }

    if (stateIs(battle, g_btlMainMasks.guestTurn)) {
        btlPassTurn(battle);
        return;
    }
    if (showGuest(battle) && battle->selectedSlot != NULL &&
        (unitMapIdToCategory(battle->selectedSlot->id, 0) == 1 ||
         unitMapIdToCategory(battle->selectedSlot->id, 0) == 4) &&
        gameFlagIsSet(0xD1) && !gameFlagIsSet(0xED) && !stateIs(battle, g_btlMainMasks.state18))
        btlQueueHelpMessage(0, 0, 0, 0x47, 0);
    battle->stateFlags64.bits |= g_btlMainMasks.guestTurn;
    btlRequestState(STATE_GUEST_TURN);
}

} /* extern "C" */

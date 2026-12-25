#ifndef SMT4A_BATTLE_BTLMAINMASKS_H
#define SMT4A_BATTLE_BTLMAINMASKS_H

#include "battle/BtlGlobals.h"
#include "battle/btlMain.h"

/* The flag masks g_btlMain holds, one constant each: the same bits as IV's literals in BtlMainState.battleMask and
 * BtlEntry.flags. BtlMainGlobalsA shows some of them under the name one file uses them for. */
struct BtlMainMasksA {
    /* 0x000 */ u8 unk000[0x58];
    /* Flags of an entry (BtlCombatantEntryA.flags). */
    /* 0x058 */ u64 entryPresent;          /* bit 0 */
    /* 0x060 */ u64 entryHero;             /* bit 1 */
    /* 0x068 */ u64 entryDemon;            /* bit 3 */
    /* 0x070 */ u64 entryEnemy;            /* bit 4 */
    /* 0x078 */ u64 entryGuest;            /* bit 5 */
    /* 0x080 */ u64 entryDown;             /* bit 6 */
    /* 0x088 */ u64 entry8;                /* bit 8 */
    /* 0x090 */ u64 entryRecruited;        /* bit 20 */
    /* 0x098 */ u64 entrySummoned;         /* bit 21 */
    /* 0x0A0 */ u64 entryRecruitRolled;    /* bit 28 */
    /* 0x0A8 */ u64 entryNotInOrder;       /* bit 36 */
    /* 0x0B0 */ u64 entry39;               /* bit 39: cleared when its side's turn starts */
    /* 0x0B8 */ u64 entry40;               /* bit 40 */
    /* Flags of the battle (BtlMainStateA.stateFlags64). */
    /* 0x0C0 */ u64 state0;                /* bit 0 */
    /* 0x0C8 */ u64 ambush;                /* bit 1: the enemies strike first */
    /* 0x0D0 */ u64 enemyTurn;             /* bit 2: the enemies act, not the party */
    /* 0x0D8 */ u64 state3;                /* bit 3 */
    /* 0x0E0 */ u64 uiOpened;              /* bit 4 */
    /* 0x0E8 */ u64 state6;                /* bit 6 */
    /* 0x0F0 */ u64 actAgain;              /* bit 7: the acting unit keeps its place in the order (a talk that lets it go on) */
    /* 0x0F8 */ u64 state8;                /* bit 8 */
    /* 0x100 */ u64 state9;                /* bit 9 */
    /* 0x108 */ u64 guestTurn;             /* bit 12: the guest acts between the party and the enemies */
    /* 0x110 */ u64 state13;               /* bit 13: no guest's turn follows */
    /* 0x118 */ u64 state14;               /* bit 14: turns into state15 when the party's turn starts */
    /* 0x120 */ u64 state15;               /* bit 15 */
    /* 0x128 */ u64 state16;               /* bit 16 */
    /* 0x130 */ u64 state18;               /* bit 18: the battle is worth a fixed score */
    /* 0x138 */ u64 state20;               /* bit 20 */
    /* 0x140 */ u64 orderReady;            /* bit 21: the turn order is set already */
    /* 0x148 */ u64 state23;               /* bit 23 */
    /* 0x150 */ u64 orderAdvanced;         /* bit 24 */
    /* 0x158 */ u64 state25;               /* bit 25 */
    /* 0x160 */ u64 state26;               /* bit 26 */
    /* 0x168 */ u64 state27;               /* bit 27 */
    /* 0x170 */ u64 state31;               /* bit 31 */
    /* 0x178 */ u64 state32;               /* bit 32 */
    /* 0x180 */ u64 state34;               /* bit 34 */
    /* 0x188 */ u64 state35;               /* bit 35 */
    /* 0x190 */ u64 partnerAttack;         /* bit 36: the partners' joint attack, in the place of the guest's turn */
    /* 0x198 */ u64 state37;               /* bit 37 */
    /* 0x1A0 */ u64 state38;               /* bit 38 */
    /* 0x1A8 */ u64 fixedOrder;            /* bit 39: a combatant holds an order of its own (actionList.queryValue) */
    /* 0x1B0 */ u64 state40;               /* bit 40: cleared when a turn has started */
    /* 0x1B8 */ u64 guestCutIn;            /* bit 44: the guest acts in the middle of the party's turn */
    /* 0x1C0 */ u64 guestSkill;            /* bit 45: the guest answers the enemies' turn with a skill */
    /* 0x1C8 */ u64 defeatSuppressed;      /* bit 47 */
    /* 0x1D0 */ u64 state48;               /* bit 48 */
    /* 0x1D8 */ u64 state49;               /* bit 49 */
    /* 0x1E0 */ u64 keepCutIn;             /* bit 50: the cut-in is not rolled again */
    /* Flags of the debug editor (BtlMainStateA.markerMasks). */
    /* 0x1E8 */ u64 marker1;               /* bit 1 */
    /* 0x1F0 */ u64 markerHoldOrder;       /* bit 4: IV: editor flag 0x10 */
    /* 0x1F8 */ u8 unk1F8[0x28];
    /* 0x220 */ u64 markerAlwaysRecruit;   /* bit 21: the last enemy always asks to join (battleTryRecruitEnemy) */
    /* 0x228 */ u64 markerNoGuestTurn;     /* bit 27 */
};
typedef char BtlMainMasksACheck[
    offsetof(BtlMainMasksA, markerHoldOrder) == offsetof(BtlMainGlobalsA, markerHoldOrder) &&
    offsetof(BtlMainMasksA, markerAlwaysRecruit) == 0x220 &&
    offsetof(BtlMainMasksA, markerNoGuestTurn) == 0x228 ? 1 : -1];

#define g_btlMainMasks (*(const BtlMainMasksA *)&g_btlMain)

/* Whether the entry is in the battle and has not fallen. */
static __inline bool btlEntryStands(const BtlCombatantEntryA *entry)
{
    return (entry->flags & g_btlMainMasks.entryPresent) != 0 && (entry->flags & g_btlMainMasks.entryDown) == 0;
}

/* Asks the battle's main process for its next state. */
static __inline void btlRequestState(u32 state)
{
    if (g_btlMain.state != NULL)
        g_btlMain.state->phase = state;
}

#endif

#ifndef BATTLE_BTLAILMENTLIST_H
#define BATTLE_BTLAILMENTLIST_H

#include "common.h"

/* An ailment kind is a bit number of a combatant's statusFlags: 3 HEALS_ONE, 4 the smirk, 7 TAKES_MORE, 9 DEALS_LESS
 * (battle/BtlStatusFlags.h). battle/BtlRolls.h includes this after defining BTL_AILMENT_SLOTS, the number of
 * affinity slots of the game. A skill can also name a group of kinds, which ailmentListFill
 * (battle/BtlRolls.h) lists. */
#define BTL_AILMENT_DEATH 1   /* an instant kill: works by the attack's own element */
#define BTL_AILMENT_SMIRK 4

extern "C" {
/* The affinity slot (BtlUnitData.values) that protects from an ailment kind, 0 for none. */
u32 ailmentGetAffinitySlot(u32 kind);
}

struct AilmentList {
    s32 count;
    u32 kinds[11];
    u32 slots[BTL_AILMENT_SLOTS];
};

static __inline void ailmentListAdd(AilmentList *list, u32 kind)
{
    list->slots[list->count] = ailmentGetAffinitySlot(kind);
    list->kinds[list->count] = kind;
    list->count++;
}

/* The bits of the listed kinds in statusFlags. */
static __inline u32 ailmentListMask(const AilmentList *list)
{
    u32 mask = 0;
    for (s32 i = 0; i < list->count; i++)
        mask |= 1u << list->kinds[i];
    return mask;
}

#endif

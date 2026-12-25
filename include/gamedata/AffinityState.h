/* How a combatant responds to an element: the state a packed affinity (NkmBaseRecord.affinities, EquipmentRecord.affinities,
 * BtlUnitData.values, BtlUnitDataA.values) holds in its bits 10 and up; bits 0-9 are the percentage of the damage taken.
 *
 * Read from the code that acts on the states: Apocalypse's btlDowngradeRandomResistance steps repel and drain down to null,
 * null to resist at 50%, resist to normal at 100% and normal to weak at 125%; btlSkillHitFlags gives state 1 and 3 the hit
 * flags of the counters that null and repel an attack, state 4 a third one, and halves the damage where a passive skill
 * resists. affinityShouldReplaceState orders them drain, repel, null, resist, weak. */
#ifndef GAMEDATA_AFFINITYSTATE_H
#define GAMEDATA_AFFINITYSTATE_H

#include "common.h"

enum AffinityState {
    AFFINITY_NORMAL = 0,
    AFFINITY_NULL = 1,
    AFFINITY_WEAK = 2,
    AFFINITY_REPEL = 3,
    AFFINITY_DRAIN = 4,
    AFFINITY_RESIST = 5
};

/* The state of a packed affinity. */
static __inline u32 affinityGetState(u16 affinity)
{
    return affinity >> 10;
}

#endif

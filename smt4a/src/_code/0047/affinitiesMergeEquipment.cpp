#include "gamedata/InheritedAffinities.h"
#include "gamedata/EquipmentRecordA.h"

extern "C" {
s32 affinityShouldReplaceState(u32 current, u32 candidate);

/* Merges the two equipment records' affinity states into `affinities` (state in the top six bits, a signed
 * ten-bit modifier below), adding the winning record's modifier, as IV's FUN_00394edc does; a positive
 * replaceAffinities on the second record replaces the merged affinity with its own. */
void affinitiesMergeEquipment(const AffinitySourcePair *equipment, u16 *affinities)
{
    const EquipmentRecordA *sources[2] = { NULL, NULL };
    if (equipment->first != 0)
        sources[0] = itemTableGetEquipmentRecord(equipment->first);
    if (equipment->second != 0)
        sources[1] = itemTableGetEquipmentRecord(equipment->second);
    for (s32 affinity = 0; affinity < 21; ++affinity) {
        s32 modifier = 0;
        bool replaced = false;
        u16 replacementState = 0;
        s32 replacementModifier = 0;
        for (u32 source = 0; source < 2; ++source) {
            if (sources[source] == NULL)
                continue;
            u8 state = (u8)(sources[source]->affinities[affinity].raw >> 10);
            if (affinityShouldReplaceState(*affinities >> 10, state)) {
                *affinities = (*affinities & 0x3FF) | ((state << 10) & 0xFC00);
                modifier = sources[source]->affinities[affinity].fields.modifier;
            }
            if (source == 1 && sources[1]->replaceAffinities > 0) {
                replacementState = sources[1]->affinities[affinity].raw >> 10;
                replacementModifier = sources[1]->affinities[affinity].fields.modifier;
                replaced = true;
            }
        }
        if (replaced) {
            *affinities = (*affinities & 0x3FF) | ((replacementState << 10) & 0xFC00);
            *affinities = (*affinities & 0xFC00) | (replacementModifier & 0x3FF);
        } else {
            *affinities = (*affinities & 0xFC00) | (((*affinities & 0x3FF) + modifier) & 0x3FF);
        }
        ++affinities;
    }
}
}

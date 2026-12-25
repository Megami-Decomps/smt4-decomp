#ifndef GAMEDATA_INHERITEDAFFINITIES_H
#define GAMEDATA_INHERITEDAFFINITIES_H
#include "common.h"
#include <stddef.h>
struct AffinitySourcePair {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ u16 first;
    /* 0x0A */ u8 unk0A[2];
    /* 0x0C */ u16 second;
};
typedef char AffinitySourcePairOffsetsCheck[offsetof(AffinitySourcePair, first) == 8 &&
    offsetof(AffinitySourcePair, second) == 0xC ? 1 : -1];

extern "C" {
/* Merge the affinities of the two equipment items named in a demon or player record into `affinities`, one
 * halfword each with the state in the top six bits (IV: 18 of them; Apocalypse: 21). */
void affinitiesMergeEquipment(const AffinitySourcePair *record, u16 *affinities);
void affinitiesMergeEquipment(const AffinitySourcePair *record, u16 *affinities);
}
#endif

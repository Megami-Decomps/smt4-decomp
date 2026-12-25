#include "map/MapGimicGlobal.h"
#include "map/LmapGlobals.h"
#include "shard/W6_W6Match1_PositionedStream.h"

extern "C" {

/* Requests the nearest active gimmick of the selected interaction kind. */
void FUN_003128d8(void)
{
    s32 bestIndex;
    s32 bestDistance;
    s32 i;
    MapGimicEntryA *entry;
    s32 distance;
    MapGimicEntryA *best;

    enum { GIMIC_INTERACTION_KIND = 0xF };
    bestIndex = -1;
    bestDistance = 99999;
    for (i = 0; i < MAP_GIMIC_ENTRIES; ++i) {
        entry = &g_mapGimic->entries[i];
        if (entry->active != 0 && entry->kind == GIMIC_INTERACTION_KIND) {
            distance = (s32)distSpatial(g_lmapScene->pose.position, entry->position);
            if (distance < bestDistance) {
                bestDistance = distance;
                bestIndex = i;
            }
        }
    }
    if (bestIndex == -1) {
        return;
    }
    best = &g_mapGimic->entries[bestIndex];
    best->motion = 1;
    best->requested = 1;
}
} /* extern "C" */

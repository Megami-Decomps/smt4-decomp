#include "map/MapIfGlobals.h"
#include "map/MapNpc.h"
#include "game/GameStateA.h"
#include "AsdSDK/Source/Snd/SoundActorQueue.h"

namespace {
enum { MAP_TARGET_SOUND = 0x10002ab };
}

/* Selects the map interaction target and resets its motion. */
extern "C" void mapIfSelectTarget(s32 mode, s32 id)
{
    MapIfStateA *state = g_mapIf.state;
    MapIfRecord *record = &state->primary;
    if (state->unk16 == mode && record->selectionModelId == id)
        return;
    state->unk16 = mode;
    if (mode != 0) {
        record->selectionModelId = id;
        if (g_gameState.mapId > 100) {
            MapVector point = mapVectorScaledInline(&g_mapNpcWork->npcs[id].position, 1.0f / 3.0f);
            SoundActorQueuePosition position = { point.x, point.y, point.z };
            soundActorStartOnFreeChannel(MAP_TARGET_SOUND, position);
        } else {
            const MapVector &point = g_mapNpcWork->npcs[id].position;
            SoundActorQueuePosition position = { point.x, point.y, point.z };
            soundActorStartOnFreeChannel(MAP_TARGET_SOUND, position);
        }
        record->start.x = 0.0f;
        record->start.y = 20.0f;
        record->start.z = 0.0f;
        record->progress = 0.0f;
        record->angle = 0.0f;
        record->current = record->start;
    } else {
        state->unk18 = 0;
    }
}

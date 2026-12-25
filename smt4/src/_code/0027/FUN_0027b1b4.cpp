#include "map/MapStateSlots.h"

extern "C" {

extern MapStateSlots *g_mapStateSlots;
void mapCollisionQueueBoxWalls(MapVector position, f32 angle, f32 width, u16 tag, f32 height, f32 depth);

/* Queues collision boxes for the active map slots of the supported kinds (3-5 wide, 7 narrow). */
void FUN_0027b1b4(void)
{
    for (s32 i = 0; i < 32; ++i) {
        MapStateSlot *slot = &g_mapStateSlots->slots[i];
        if (slot->active) {
            if (slot->motion.modelIndex == 3 || slot->motion.modelIndex == 4 ||
                slot->motion.modelIndex == 5) {
                mapCollisionQueueBoxWalls(slot->motion.point, slot->motion.heading, 80.0f, 0, 70.0f, 36.0f);
            } else if (slot->motion.modelIndex == 7) {
                mapCollisionQueueBoxWalls(slot->motion.point, slot->motion.heading, 60.0f, 0, 70.0f, 36.0f);
            }
        }
    }
}

} /* extern "C" */

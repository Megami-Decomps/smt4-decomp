/* NON_MATCHING: the global is read at every use like retail; only the slot and slot + 0xB00 addresses are exchanged (retail r1/r2). */
#include "map/LmapMainGlobals.h"

struct MapObject {
    u8 unk000[0x1F6];  // 0x000
    u8 active;         // 0x1F6
};

struct MapObjectTable {
    MapObject **objects; // 0x00
};

extern "C" {


/* Sets the slot's active flag and mirrors it to the slot's map object when the slot is linked. */
void lmapSlotSetVisible(s32 index, s32 enable)
{
    if (g_lmapMainState == NULL) {
        return;
    }
    if (enable != 0) {
        if (g_lmapMainState->slots[index].shown != 0) {
            return;
        }
        g_lmapMainState->slots[index].shown = 1;
        if (g_lmapMainState->slots[index].registered == 0) {
            return;
        }
        static_cast<MapObjectTable *>(g_lmapMainState->markerModels)->objects[index]->active = 1;
    } else {
        if (g_lmapMainState->slots[index].shown == 0) {
            return;
        }
        g_lmapMainState->slots[index].shown = 0;
        if (g_lmapMainState->slots[index].registered == 0) {
            return;
        }
        static_cast<MapObjectTable *>(g_lmapMainState->markerModels)->objects[index]->active = 0;
    }
}

} /* extern "C" */

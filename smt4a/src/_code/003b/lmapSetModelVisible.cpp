#include "common.h"
#include "classes/Obj4209cc.h"
#include "map/LmapMainGlobals.h"
#include "Model/MoriModelContent.h"
#include "shard/W4_Match1b_RegisteredHandle.h"

extern "C" {

enum { LMAP_MODEL_HIDDEN = 3 }; /* Visibility bits in the registered handle's id. */

/* Shows or hides map model `index`, updating its model node's visibility bits once it is registered. */
void lmapSetModelVisible(s32 index, s32 show)
{
    if (g_lmapMainState == NULL) {
        return;
    }
    if (show) {
        if (!g_lmapMainState->modelSlots[index].shown) {
            g_lmapMainState->modelSlots[index].shown = 1;
            if (g_lmapMainState->modelSlots[index].registered) {
                RegisteredHandle *handle = (RegisteredHandle *)ptrVectorAt(g_lmapMainState->model->binding, index);
                handle->id &= ~LMAP_MODEL_HIDDEN;
            }
        }
    } else if (g_lmapMainState->modelSlots[index].shown) {
        g_lmapMainState->modelSlots[index].shown = 0;
        if (g_lmapMainState->modelSlots[index].registered) {
            RegisteredHandle *handle = (RegisteredHandle *)ptrVectorAt(g_lmapMainState->model->binding, index);
            handle->id |= LMAP_MODEL_HIDDEN;
        }
    }
}

} /* extern "C" */

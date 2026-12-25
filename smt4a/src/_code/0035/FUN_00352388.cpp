/* NON_MATCHING: the home vectors now go through VFP locals, target first (as in IV's FUN_002df4f8); remaining: retail
 * keeps each vector's x apart from y/z (s0/s1, then s2-s5), where armcc pairs x/y and loads z apart. */
#include "map/LmapViewGlobals.h"
#include "classes/Obj557af8.h"

extern "C" {

void lmapCameraUpdate(void);
s32 mapStateGet(void);
void settings5BSetValue(s32 value);

/* Destroys the view's owned object and resets its eye and target (current and previous) to the home pose. */
void FUN_00352388(void)
{
    if (g_lmapViewHolder.view->clip != NULL) {
        delete g_lmapViewHolder.view->clip;
        g_lmapViewHolder.view->clip = NULL;
    }
    const MapVector target = g_lmapViewHolder.view->homeTarget;
    g_lmapViewHolder.view->target = target;
    const MapVector eye = g_lmapViewHolder.view->homeEye;
    g_lmapViewHolder.view->eye = eye;
    g_lmapViewHolder.view->savedTarget = target;
    g_lmapViewHolder.view->savedEye = eye;
    g_lmapViewHolder.view->unk2B8 = 0;
    g_lmapViewHolder.view->unk304 = 0;
    lmapCameraUpdate();
    if (mapStateGet()) {
        settings5BSetValue(1);
    }
}

} /* extern "C" */

/* NON_MATCHING: the stack slots of the vertex arrays and vectors differ, and retail indexes
 * rearDistance anew for the second product. */
#include "map/LmapViewGlobals.h"
#include "shard/W5_W5Match7_SceneState.h"
#include "shard/W6_W6Match6_CollisionQuad.h"
#include "util/TrigF32.h"

extern "C" {
u8 mapCollisionGetStoredVectors(CollisionVector *first, CollisionVector *second,
                                CollisionVector *third, CollisionVector *fourth);
s32 lmapResolveContextValue(void);
f32 FUN_0029406c(const f32 *vertexX, const f32 *vertexY, const f32 *vertexZ, f32 x, f32 z);

/* Sets the camera's raised height from the stored collision triangle under the point behind the
 * player, relative to the player's height. */
void lmapCameraUpdateRaisedHeight(void)
{
    CollisionVector first, second, third, fourth;

    g_lmapViewHolder.view->raised = 0.0f;
    if (mapCollisionGetStoredVectors(&first, &second, &third, &fourth)) {
        f32 vertexX[3], vertexY[3], vertexZ[3];
        vertexX[0] = first.x;
        vertexY[0] = first.y;
        vertexZ[0] = first.z;
        vertexX[1] = second.x;
        vertexY[1] = second.y;
        vertexZ[1] = second.z;
        vertexX[2] = third.x;
        vertexY[2] = third.y;
        vertexZ[2] = third.z;
        s32 context = lmapResolveContextValue();
        f32 x = g_lmapScene->pose.position.x -
                libm_sinf(g_lmapViewHolder.view->heading * 0.017453292f) *
                    g_lmapViewHolder.view->rearDistance[context];
        f32 z = g_lmapScene->pose.position.z -
                libm_cosf(g_lmapViewHolder.view->heading * 0.017453292f) *
                    g_lmapViewHolder.view->rearDistance[context];
        g_lmapViewHolder.view->raised =
            FUN_0029406c(vertexX, vertexY, vertexZ, x, z) - g_lmapScene->pose.position.y;
    }
}

} /* extern "C" */

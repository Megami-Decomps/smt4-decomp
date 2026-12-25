#include "battle/btlCamera.h"
#include <math.h>

/* The distance between two points (the operation of smt4a distSpatial). */
static __inline f32 positionDistance(const BtlCameraVector3 &a, const BtlCameraVector3 &b)
{
    f32 squared = (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
    return sqrtf(squared);
}

extern "C" {

/* Starts the camera's settle mode `mode`; drops the settle flag again when the camera's two points are within 0.01 of each other. */
void btlCameraStartMove(BtlCameraA *camera, u32 mode)
{
    camera->settleMode = mode;
    camera->settleState = 0;
    camera->flags |= 0x80000;
    f32 distance = positionDistance(camera->span.from, camera->span.to);
    if (distance >= -0.01f && distance <= 0.01f) {
        camera->flags &= ~0x80000;
    }
}

} /* extern "C" */

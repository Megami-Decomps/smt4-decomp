#include "common.h"
#include <math.h>

struct Position {
    f32 x, y, z;
};

struct MovingObject {
    u8 unk00[4];       // 0x00
    u32 unk04;         // 0x04
    u8 unk08[4];       // 0x08
    Position from;     // 0x0C
    Position to;       // 0x18
    u8 unk24[0x610];   // 0x24
    u32 flags;         // 0x634
    u8 unk638[0xF0];   // 0x638
    u32 unk728;        // 0x728
    u32 unk72C;        // 0x72C
};

/* The distance between two points (the operation of smt4a distSpatial). */
static __inline f32 positionDistance(const Position &a, const Position &b)
{
    f32 squared = (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
    return sqrtf(squared);
}

extern "C" {

/* Records the new value, flags the object as moving and clears the flag again when it is within 0.01 of its target. */
void btlCameraStartMove(MovingObject *object, u32 value)
{
    object->unk72C = value;
    object->unk728 = 0;
    object->flags |= 0x80000;

    f32 distance = positionDistance(object->from, object->to);

    if (distance >= -0.01f && distance <= 0.01f) {
        object->flags &= ~0x80000;
    }
}

} /* extern "C" */

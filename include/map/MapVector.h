/* A position or direction in map space: three floats. */
#ifndef MAP_MAPVECTOR_H
#define MAP_MAPVECTOR_H

#include "common.h"

struct MapVector {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
};

/* nn::math's VEC3Sub, VEC3Add and VEC3Scale header inlines for map vectors. */
static __inline MapVector mapVectorSub(MapVector a, const MapVector &b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    return a;
}

static __inline MapVector *mapVectorAdd(MapVector *out, const MapVector *a, const MapVector *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}

static __inline MapVector *mapVectorScale(MapVector *out, const MapVector *v, f32 scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
    return out;
}

/* mapVectorScale returning the scaled copy. It is the body of Apocalypse's mapVectorScaled, which the map interface
   inlines for NPC target audio; mapVectorScaled itself keeps the body written out (calling this changes its loads). */
static __inline MapVector mapVectorScaledInline(const MapVector *vector, f32 scale)
{
    MapVector scaled;
    mapVectorScale(&scaled, vector, scale);
    return scaled;
}

#endif

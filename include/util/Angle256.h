#ifndef UTIL_ANGLE256_H
#define UTIL_ANGLE256_H

#include "common.h"

/* The angle of (y, x), 256 units to the turn. */
extern "C" f32 mathAtan2Angle256(f32 y, f32 x);

/* The angle of (y, x) in radians. */
static __inline f32 atan2Radians(f32 y, f32 x)
{
    return mathAtan2Angle256(y, x) * 0.02454369328916073f;
}

#endif

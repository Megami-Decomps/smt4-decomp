/* NON_MATCHING: retail computes each column's and unit axis's address differently, stores the normalized vector
 * with vstm and loads whole vectors for the scaled axes. */
#include "gfx/ResourceBounds.h"
#include "nw/math/MTX44Transform.h"
#include "nw/math/VEC3.h"

using nw::math::VEC3;
using nw::math::VEC3Value;

/* Takes the box's unit axes from the columns of its rotation and scales them by the half extents. */
extern "C" void orientedBoundsUpdateAxes(OrientedBounds *bounds)
{
    for (s32 i = 0; i < 3; i++) {
        bounds->unitAxes[i] = VEC3Value(bounds->rotation.m[0][i], bounds->rotation.m[1][i], bounds->rotation.m[2][i]);
        VEC3 *axis = &bounds->unitAxes[i];
        if (axis->x == 0.0f && axis->y == 0.0f && axis->z == 0.0f)
            return;
        nw::math::VEC3Normalize(axis, axis);
    }
    nw::math::VEC3Scale(&bounds->scaledAxes[0], &bounds->unitAxes[0], bounds->halfExtents.x);
    nw::math::VEC3Scale(&bounds->scaledAxes[1], &bounds->unitAxes[1], bounds->halfExtents.y);
    nw::math::VEC3Scale(&bounds->scaledAxes[2], &bounds->unitAxes[2], bounds->halfExtents.z);
}

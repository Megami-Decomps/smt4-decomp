/* NON_MATCHING: the track and bindings pointers swap r7/r8, the curve's range is loaded without
 * retail's copy of the wrapped frame and the key pointer is taken with writeback. */
#include "gfx/AnimBinding.h"

/* The curve's key at `time`; a curve of one key is constant. */
static __inline s32 sampleBoolCurve(const AnimBoolCurve *curve, f32 time)
{
    if (curve->keyCount == 1) {
        if (curve->keys[0] & 1) {
            return 1;
        }
        return 0;
    }
    f32 frame = FUN_001b3780(&curve->range, time) - curve->range.start;
    if (curve->range.end == frame) {
        u32 last = curve->keyCount - 1;
        if (curve->keys[last >> 3] & (1 << (last & 7))) {
            return 1;
        }
        return 0;
    }
    u32 key = (u32)frame;
    if (curve->keys[key >> 3] & (1 << (key & 7))) {
        return 1;
    }
    return 0;
}

extern "C" {

/* Writes each visibility track's key to the material bit it is bound to, or to the single flag. */
void uvAnimApplyVisibility(AnimBinding *anim, UvAnimStates *states, const UvAnimBindings *bindings, f32 time)
{
    for (u32 i = 0; i < anim->trackCount; i++) {
        if (bindings->materials[i] == 0xffff) {
            continue;
        }
        const AnimVisibilityTrack *track = (const AnimVisibilityTrack *)anim->tracks[i];
        bool visible = sampleBoolCurve(&track->curve, time);
        if (track->info.target != 0x32) {
            states->visible = visible;
        } else {
            u32 material = bindings->materials[i];
            if (visible) {
                states->visibilityBits[material >> 3] |= 1 << (material & 7);
            } else {
                states->visibilityBits[material >> 3] &= ~(1 << (material & 7));
            }
        }
    }
}

} /* extern "C" */

#include "shard/AnimCurve.h"

extern "C" f32 __hardfp_floorf(f32 value);

/* The key immediately preceding the rounded sample frame. */
static __inline const PackedScalarAnimKey *findKey(const PackedScalarAnimCurve *curve, f32 frame)
{
    // A float at offset four cannot be added inside the halfword-aligned unk02 padding.
    struct SampledCurveView {
        u16 keyCount;
        u16 unk02;
        f32 inverseDuration;
        f32 valueScale;
        f32 valueBase;
        f32 timeScale;
        PackedScalarAnimKey keys[1];
    };
    typedef char SampledCurveLayoutCheck[
        offsetof(SampledCurveView, inverseDuration) == 4 &&
        offsetof(SampledCurveView, keys) == 0x14 ? 1 : -1];
    const SampledCurveView *source = (const SampledCurveView *)curve;
    /* The exact time estimates the key index; the search compares the nearest whole frame. */
    f32 sampleTime = frame;
    frame /= source->timeScale;
    frame += 0.5f;
    u32 roundedFrame = (u32)__hardfp_floorf(frame);
    const PackedScalarAnimKey *key = source->keys;
    if (key->frame <= roundedFrame) {
        key = source->keys + source->keyCount - 1;
        if (roundedFrame < key->frame) {
            u32 estimate = (u32)(source->inverseDuration * ((f32)(source->keyCount - 1) * sampleTime));
            key = source->keys + estimate;
            if (roundedFrame < key->frame) {
                do {
                    --key;
                } while (roundedFrame < key->frame);
            } else {
                do {
                    ++key;
                } while (key->frame <= roundedFrame);
                --key;
            }
        }
    }
    return key;
}

/* The key's value field as a float. */
static __inline f32 keyGetValue(const PackedScalarAnimKey *key)
{
    return key->value;
}

/* The curve's value at `frame`: its preceding key's value, scaled and offset. */
extern "C" f32 FUN_003f8c80(const PackedScalarAnimCurve *curve, f32 frame)
{
    return keyGetValue(findKey(curve, frame)) * curve->valueScale + curve->valueBase;
}

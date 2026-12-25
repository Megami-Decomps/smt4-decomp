/* NON_MATCHING: 40 lines (shape 18): the speed re-reads positionFrame as uiSlidingSpriteAdvance does, which keeps the
 * frame-0 block inline as in retail; retail still schedules the frame-0 stores differently, predicates the arrival
 * stores of the reverse test, and returns `finished` through a copy in r0 after the `updated` store. */
#include "ui/UiSpriteApi.h"

extern "C" {

s32 FUN_00296284(UiSpriteState *sprite, s32 reverse, s32 vertical)
{
    s32 frame = (s16)sprite->positionFrame;
    if (frame == 0) {
        if (!vertical) {
            sprite->x = 320 * 4096;
            sprite->y = 0;
        } else {
            sprite->y = 320 * 4096;
            sprite->x = 0;
        }
        if (reverse) {
            sprite->x = -sprite->x;
            sprite->y = -sprite->y;
        }
    }
    s32 speed = 75;
    if ((s16)sprite->positionFrame > 0) {
        speed = 75 - (s16)sprite->positionFrame * 5;
        if (speed < 0)
            speed = 0;
    }
    if (reverse)
        speed = -speed;
    if (vertical) {
        sprite->y -= speed << 12;
        s32 position = sprite->y >> 12;
        if ((reverse != 0 && position >= 0) || (reverse == 0 && position <= 0)) {
            sprite->y = 0;
            sprite->positionDone = 1;
        } else {
            sprite->finished = 0;
        }
    } else {
        sprite->x -= speed << 12;
        s32 position = sprite->x >> 12;
        if ((reverse != 0 && position >= 0) || (reverse == 0 && position <= 0)) {
            sprite->x = 0;
            sprite->positionDone = 1;
        } else {
            sprite->finished = 0;
        }
    }
    sprite->positionFrame = frame + 1;
    uiSpriteAdvanceAlphaTrack(sprite);
    controllerUpdateUniformScaleTrack(sprite);
    spriteSequencePlayerAdvance(sprite);
    if (sprite->positionDone && sprite->alphaDone && sprite->scaleDone && sprite->frameDone)
        sprite->finished = 1;
    else
        sprite->finished = 0;
    sprite->updated = 1;
    return sprite->finished;
}
}

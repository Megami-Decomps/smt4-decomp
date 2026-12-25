/* NON_MATCHING: 25 lines: retail loads the duck address into r0 between the enable test and its branch and shares the active-flag
 * store between both arms (the clear arm stores it last); the build loads the address in each arm. */
#include "AsdSDK/Source/Snd/AsdSoundSystem.h"

extern "C" {
extern AsdSndDuck g_asdSoundDuck;
extern AsdSndStatusApoc g_asdSoundStatus;

/* Sets up (or, with enable == 0, clears) the ducking of slot A while something louder plays. */
void asdSoundDuckSetup(f32 level, s32 enable, u32 holdFrames, u32 unk08, u32 fadeInFrames, u32 fadeOutFrames)
{
    if (enable != 0) {
        AsdSndDuck *duck = &g_asdSoundDuck;
        duck->flags |= 1;
        duck->level = level;
        if (duck->level <= 0.0f) {
            duck->level = 0.0f;
        }
        if (duck->level > 1.0f) {
            duck->level = 1.0f;
        }
        duck->holdFrames = holdFrames;
        duck->fadeInFrames = fadeInFrames;
        duck->fadeOutFrames = fadeOutFrames;
        duck->unk08 = unk08;
        if (g_asdSoundStatus.hasStream == 0) {
            return;
        }
        duck->active = 1;
    } else {
        AsdSndDuck *duck = &g_asdSoundDuck;
        duck->active = 0;
        duck->holdFrames = 0;
        duck->level = 0.0f;
        duck->fadeInFrames = 0;
        duck->fadeOutFrames = 0;
        duck->unk08 = 0;
        duck->timer = 0;
        duck->fading = 0;
        duck->flags = 0;
    }
}

} /* extern "C" */

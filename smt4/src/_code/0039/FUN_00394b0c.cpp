#include "battle/BtlMainAccess.h"
#include "common.h"

extern "C" {

u32 messageVoiceBankGet(void);
void voiceRequestPlayFile(s32 a, u32 id, u32 value, s32 b, f32 x, f32 y);

/* Plays one of two sounds, chosen by whether the party is down to one member. */
void FUN_00394b0c(void)
{
    if (btlGetMainState()->activeCount.party <= 1) {
        voiceRequestPlayFile(1, 0x7A576, messageVoiceBankGet(), 4, 0.707f, 0.707f);
    } else {
        voiceRequestPlayFile(1, 0x7A5D0, messageVoiceBankGet(), 4, 0.707f, 0.707f);
    }
}

} /* extern "C" */

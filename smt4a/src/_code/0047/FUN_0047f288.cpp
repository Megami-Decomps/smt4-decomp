/* NON_MATCHING: only the placement of the second volume copy (vmov s1, s0) differs. */
#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"

extern "C" {
u32 messageVoiceBankGet(s32 actor);
void voiceRequestPlayFileByName(const char *voice, u32 enabled, u32 kind, u32 flags, f32 leftVolume, f32 rightVolume);

// Play the fixed battle voice cue at equal channel volumes.
void FUN_0047f288(void)
{
    s16 actor = *reinterpret_cast<s16 *>(btlGetMainState()->commandWords);
    f32 volume = 0.707f;
    voiceRequestPlayFileByName("I001026", messageVoiceBankGet(actor), 2, 0, volume, volume);
}
}

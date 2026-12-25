#include "common.h"
#include "code/Code002b_Smt4.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {

u8 messageVoiceFlagsGet(void)
{
    return g_soundObjectTable.voiceFlags;
}

} /* extern "C" */

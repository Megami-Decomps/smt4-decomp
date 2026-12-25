#include "common.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {

u8 messageVoiceBankGet(void)
{
    return g_soundObjectTable.voiceBank;
}

} /* extern "C" */

#include "common.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {

void titleConfigSetAudioFlag(u8 value)
{
    g_soundObjectTable.voiceBank = value;
}

} /* extern "C" */

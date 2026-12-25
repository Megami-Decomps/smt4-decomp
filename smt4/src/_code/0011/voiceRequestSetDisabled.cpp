#include "common.h"
#include "AsdSDK/Source/Sys/File/AsdFile.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {

void voiceRequestSetDisabled(u8 value)
{
    g_soundObjectTable.disabled = value;
}

} /* extern "C" */

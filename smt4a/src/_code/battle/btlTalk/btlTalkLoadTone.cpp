#include "battle/BtlTalkModule.h"
#include "runtime/Stdio.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"

extern "C" {

extern const char DAT_0052a9d8[]; /* "battle/talk/TalkTone%s.mbm" */

s32 btlTalkLoadTone(BtlTalkA *talk, s32 tone)
{
    char path[128];

    if (talk->toneLoading != 0) {
        if (talk->step == BTL_TALK_RUN) {
            talk->toneLoading = 0;
            return 1;
        }
    } else if (talk->step == BTL_TALK_RUN) {
        if (talk->tone == tone) {
            return 1;
        }
        if (talk->messageFile != NULL) {
            asdMemFree(talk->messageFile);
            talk->messageFile = NULL;
        }
        talk->tone = tone;
        __2sprintf(path, DAT_0052a9d8, g_btlTalkToneNames[tone]);
        asdLoadFileAsyncSimple(path, reinterpret_cast<u32 *>(&talk->messageFile), 1);
        talk->toneLoading = 1;
        talk->step = BTL_TALK_CHANGE_TONE;
        return 0;
    }
    return 0;
}

} /* extern "C" */

#include "battle/BtlTalkModule.h"
#include "runtime/Stdio.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"

extern "C" {

extern const char DAT_004017c0[]; /* "battle/talk/TalkTone%s.mbm" */

s32 btlTalkLoadTone(BtlTalk *talk, s32 tone)
{
    char path[128];

    if (talk->toneLoading) {
        if (talk->step == BTL_TALK_RUN) {
            talk->toneLoading = 0;
            return 1;
        }
        return 0;
    }
    if (talk->step != BTL_TALK_RUN) {
        return 0;
    }
    if (talk->tone == tone) {
        return 1;
    }
    if (talk->messageFile != NULL) {
        asdMemFree(talk->messageFile);
        talk->messageFile = NULL;
    }
    talk->tone = tone;
    __2sprintf(path, DAT_004017c0, g_btlTalkToneNames[tone]);
    asdLoadFileAsyncSimple(path, reinterpret_cast<u32 *>(&talk->messageFile), 0);
    talk->toneLoading = 1;
    talk->step = BTL_TALK_CHANGE_TONE;
    return 0;
}

} /* extern "C" */

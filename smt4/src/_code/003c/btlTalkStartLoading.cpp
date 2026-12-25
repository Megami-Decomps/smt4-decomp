#include <stdio.h>
#include "battle/BtlTalkModule.h"
#include "battle/BtlEntryLookup.h"
#include "battle/BtlEffectGlobal.h"
#include "battle/BtlGlobals.h"
#include "battle/btlReflect.h"
#include "battle/btlEditor.h"
#include "gamedata/NkmBaseRecord.h"
#include "runtime/Stdio.h"
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"

extern "C" {

static const char sQuestionPathFormat[] = "battle/talk/Tone%s.tbb";
extern const char DAT_004017c0[]; /* "battle/talk/TalkTone%s.mbm" */
extern const char DAT_004017ac[]; /* "battle/talk/talk.bf" */

void btlEffectLoadTransitionFiles(BtlEffectWork *work);
bool FUN_00256940(BtlCamera *camera, const BtlMainState *battle, s32 checkMain);
void btlReflectQueueKind34(u32 actor, u32 options);

/* Requests the talk's three files for the tone of the demon talked to. */
static __inline void btlTalkRequestFiles(BtlTalk *talk, const NkmBaseRecord *record)
{
    u32 tone = record->talkAlternate;
    if (tone == BTL_TALK_NO_ALTERNATE_TONE) {
        tone = record->talkTone;
    }
    char path[128];
    sprintf(path, sQuestionPathFormat, g_btlTalkToneNames[tone]);
    asdLoadFileAsyncSimple(path, reinterpret_cast<u32 *>(&talk->questionFile), 0);
    tone = record->talkTone;
    talk->tone = tone;
    __2sprintf(path, DAT_004017c0, g_btlTalkToneNames[tone]);
    asdLoadFileAsyncSimple(path, reinterpret_cast<u32 *>(&talk->messageFile), 0);
    asdLoadFileAsyncSimple(DAT_004017ac, reinterpret_cast<u32 *>(&talk->scriptFile), 0);
}

/* The talk's first step: requests its files and those of the screen transition, and frees the camera. */
u32 btlTalkStartLoading(BtlTalk *talk)
{
    const BtlUnitData *enemy = btlFindEntryBlockByMemberId(talk->battle, talk->enemyId);
    const NkmBaseRecord *record = nkmBaseGetRecord(enemy->id);
    btlTalkRequestFiles(talk, record);
    btlEffectLoadTransitionFiles(g_btlAux);
    talk->step = BTL_TALK_START;
    BtlCamera *camera = g_btlMain;
    if (camera->unk760 >= 0 && FUN_00256940(camera, talk->battle, 1)) {
        btlReflectQueueKind34(0, 0);
    }
    return (u32)FUN_00256898(1, 0);
}

} /* extern "C" */

/* NON_MATCHING: armcc keeps the constants 1 and 2 in registers for the stores of `step` and `effectStep`, where retail
 * loads them for each store, which moves every other register. */
#include <stdio.h>
#include "battle/BtlTalkModule.h"
#include "battle/BtlCameraStaticsA.h"
#include "battle/BtlEffectGlobal.h"
#include "battle/BtlEntryLookup.h"
#include "battle/BattleHelpers_Smt4a.h"
#include "battle/BtlUiGlobal.h"
#include "battle/btlReflect.h"
#include "battle/btlEditor.h"
#include "bible/bibleAnalyze.h"
#include "code/Code0040_Smt4a.h"
#include "gamedata/NkmBaseRecordA.h"
#include "script/ScriptEntry.h"
#include "script/scrScriptProcess.h"
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"

extern "C" {

enum { FIRST_ENEMY_SLOT = 4, END_ENEMY_SLOT = 54, BUTTON_HELP_TALK = 0x3E };

void btlEffectLoadTransitionFiles(BtlEffectWorkA *work);
void btlEffectRegisterTransitionFiles(BtlEffectWorkA *work); // declcheck: local (the shared one takes its unit's own view of the work)
s32 btlEffectTransitionFilesReady(BtlEffectWorkA *work);
s32 btlEffectTransitionTexturesReady(BtlEffectWorkA *work);
u32 btlCameraCanAdvance(BtlCameraA *camera, BtlMainStateA *battle, s32 checkTransition);
void buttonHelpSetPreset(s32 preset);
void battleSelectButtonHelpPreset(s32 preset);
void btlReflectQueueSelectionMarks(s32 frame, u32 options, BtlCombatantEntryA *entry);

static const char sScriptPath[] = "battle/talk/talk.bf";
static const char sMessagePathFormat[] = "battle/talk/TalkTone%s.mbm";
static const char sQuestionPathFormat[] = "battle/talk/Tone%s.tbb";

s32 btlTalkStep(BtlTalkA *talk)
{
    switch (talk->step) {
    case BTL_TALK_LOAD: {
        char path[128];
        const BtlUnitDataA *enemy = btlFindEntryBlockByMemberId(talk->battle, talk->enemyId);
        const NkmBaseRecordA *record = nkmBaseGetRecord(enemy->id);
        sprintf(path, sQuestionPathFormat, g_btlTalkToneNames[record->talkTone]);
        asdLoadFileAsyncSimple(path, reinterpret_cast<u32 *>(&talk->questionFile), 1);
        talk->tone = record->talkTone;
        sprintf(path, sMessagePathFormat, g_btlTalkToneNames[talk->tone]);
        asdLoadFileAsyncSimple(path, reinterpret_cast<u32 *>(&talk->messageFile), 1);
        asdLoadFileAsyncSimple(sScriptPath, reinterpret_cast<u32 *>(&talk->scriptFile), 1);
        btlEffectLoadTransitionFiles(g_btlAux);
        talk->step = BTL_TALK_START;
        BtlCameraA *camera = reinterpret_cast<BtlCameraA *>(g_btlCamera.prefix.camera);
        if (camera->orientation.editor.selection >= 0 && btlCameraCanAdvance(camera, talk->battle, 1) != 0) {
            btlQueueDuplicateSuppressedAction(0, 0, 0);
        }
        FUN_004feecc(1, 0);
        break;
    }
    case BTL_TALK_START:
        switch (talk->effectStep) {
        case 0:
            if (btlEffectTransitionFilesReady(g_btlAux) == 0) {
                return 0;
            }
            btlEffectRegisterTransitionFiles(g_btlAux);
            talk->effectStep = 1;
            /* fall through */
        case 1:
            if (btlEffectTransitionTexturesReady(g_btlAux) == 0) {
                return 0;
            }
            talk->effectStep = 2;
            break;
        }
        if (talk->questionFile == NULL || talk->scriptFile == NULL || talk->messageFile == NULL) {
            return 0;
        }
        talk->process = scrScriptProcessCreate(talk->scriptFile, talk->messageFile);
        scriptProcessSetMode(talk->process, 1);
        scrScriptProcessStartEntry(talk->process, 0);
        buttonHelpSetPreset(BUTTON_HELP_TALK);
        talk->step = BTL_TALK_RUN;
        break;
    case BTL_TALK_RUN:
        if (scrRunOpcodesStub(talk->process) != 2) {
            return 0;
        }
        battleSelectButtonHelpPreset(0);
        talk->battle->talkResult.outcome = talk->result.outcome;
        talk->battle->talkResult.event = talk->result.event;
        talk->battle->talkResult.target = talk->result.target;
        if (talk->result.outcome == BTL_TALK_ENEMIES_LEAVE) {
            for (s32 slot = FIRST_ENEMY_SLOT; slot < END_ENEMY_SLOT; slot++) {
                BtlCombatantEntryA *entry = &talk->battle->entries[slot];
                if ((g_btlTalkMasks.entryPresent & entry->flags) != 0 && (g_btlTalkMasks.entryDown & entry->flags) == 0 &&
                    entry != NULL) {
                    btlReflectQueueSelectionMarks(0, 0, entry);
                }
            }
        }
        talk->step = BTL_TALK_FINISH;
        break;
    case BTL_TALK_CHANGE_TONE:
        if (talk->messageFile == NULL) {
            return 0;
        }
        talk->process->commandOwner = (u32)talk->messageFile;
        talk->step = BTL_TALK_RUN;
        break;
    case BTL_TALK_FINISH:
        if (chainCountIdUnflagged(reinterpret_cast<ChainOwner *>(g_btlActionReflect), 0) > 0) {
            return 0;
        }
        if ((g_btlTalkMasks.hidUi & talk->battle->stateFlags64.bits) != 0) {
            btlUiObjCApplyVisibility(g_btlUiBlock, 0);
            talk->battle->stateFlags64.bits &= ~g_btlTalkMasks.hidUi;
        }
        talk->step = BTL_TALK_DONE;
        break;
    case BTL_TALK_DONE:
        return -1;
    default:
        return 0;
    }
    return 0;
}

} /* extern "C" */

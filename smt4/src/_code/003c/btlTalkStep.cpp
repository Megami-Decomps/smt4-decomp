/* NON_MATCHING: armcc keeps the constant 2 in a register, where retail loads it for each store and shares one store of
 * `step` between the cases; the registers of the result copy differ, too. */
#include "battle/BtlTalkModule.h"
#include "battle/BtlEffectGlobal.h"
#include "battle/BtlEntry.h"
#include "battle/BtlUiGlobal.h"
#include "battle/btlReflect.h"
#include "code/Code0024.h"
#include "script/ScriptEntry.h"
#include "ui/ButtonHelpPreset.h"
#include "script/scrScriptProcess.h"

extern "C" {

enum { FIRST_ENEMY_SLOT = 4, END_ENEMY_SLOT = 54, BUTTON_HELP_TALK = 0x3C };

u32 btlReflectQueueSelectionMarks(s32 frame, u32 options, BtlEntry *entry);
void battleSelectButtonHelpPreset(s32 preset);
void btlEffectRegisterTransitionFiles(BtlEffectWork *work); // declcheck: local (the shared one takes its unit's own view of the work)
s32 btlEffectTransitionFilesReady(BtlEffectWork *work);
s32 btlEffectTransitionTexturesReady(BtlEffectWork *work);
s32 nodeListCountActiveById(void *reflect, s32 id);

s32 btlTalkStep(BtlTalk *talk)
{
    switch (talk->step) {
    case BTL_TALK_LOAD:
        btlTalkStartLoading(talk);
        break;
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
                BtlEntry *entry = &talk->battle->entries[slot];
                if ((entry->flags & BTL_ENTRY_FLAG_ACTIVE) != 0 && (entry->flags & BTL_ENTRY_FLAG_BLOCKED) == 0 &&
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
        if (nodeListCountActiveById(g_btlActionReflect, 0) > 0) {
            return 0;
        }
        if ((talk->battle->battleFlags & BTL_STATE_TALK_HID_UI) != 0) {
            btlUiObjCSetActive(g_btlUiBlock, 0);
            talk->battle->battleFlags &= ~BTL_STATE_TALK_HID_UI;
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

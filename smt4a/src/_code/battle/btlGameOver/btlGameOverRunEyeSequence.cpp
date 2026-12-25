#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "battle/btlUI.h"
#include "battle/btlGameOver.h"
#include "code/Code0013.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlUiGlobal.h"

struct GameOverEyeTimeline {
    s32 panelFrame, fade0Frame;
    u32 fade0;
    s32 fade1Frame;
    u32 fade1;
    s32 effectFrame;
    u32 effectId, effectParameter;
    s32 endFrame;
};
extern "C" {
extern BtlAuxA *g_btlAux; // declcheck: local (the shared declaration does not compile here or changes this unit)
extern GameOverEyeTimeline g_btlGameOverEyeTimeline;
extern const char DAT_00530eb0[]; // "Dead_eyes"
void effectRequestByName(BtlAuxA *, const char *);
u32 btlPollVersionedEffectTexture(BtlAuxA *);
void btlQueueMessageTableReflectAction(u32, u32, u32, u32, u32, u32, u32, u32);
void btlUiPanelStart(BtlUiA *);
u32 btlReflectQueuePairedParameters(s32 actor, u32 flags, u32 value, u32 parameter,
                 u32 target, u32 first, u32 second, u32 third, u32 fourth);
void slotSetRequest(u32, u32, u32);
void FUN_003f14a0(BtlMainStateA *);
void btlTalkBustUpDestroy();
void holderStopJob2(BtlMainStateA *);
void objectJobStop(BtlMainStateA *);
void btlUiSessionDestroy(BtlMainStateA *);
void eventCommandClearPending(void *);

/* Plays the game-over eye animation, then tears the battle down and picks the next state. */
u32 btlGameOverRunEyeSequence(BtlGameOverSequence *sequence)
{
    switch (sequence->phase) {
    case 0:
        effectRequestByName(g_btlAux, DAT_00530eb0);
        sequence->phase = 1;
        sequence->frame = 0;
        /* fall through while the animation becomes available */
    case 1:
        if (!btlPollVersionedEffectTexture(g_btlAux))
            break;
        sequence->phase = 2;
        /* fall through */
    case 2:
        if (sequence->frame == g_btlGameOverEyeTimeline.panelFrame) {
            btlQueueMessageTableReflectAction(0, 0, 0, 0, 7, 0, 11, 0);
            btlUiPanelStart(g_btlUiBlock);
        }
        if (sequence->frame == g_btlGameOverEyeTimeline.effectFrame)
            btlReflectQueuePairedParameters(0, 0, g_btlGameOverEyeTimeline.effectId, 16, 0, g_btlGameOverEyeTimeline.effectParameter, 0, 2, -1);
        if (sequence->frame == g_btlGameOverEyeTimeline.fade0Frame && pairedAvailabilityGetState(0) != 1 && pairedAvailabilityGetState(0) != 3)
            slotSetRequest(0, g_btlGameOverEyeTimeline.fade0, 255);
        if (sequence->frame == g_btlGameOverEyeTimeline.fade1Frame && pairedAvailabilityGetState(1) != 1 && pairedAvailabilityGetState(1) != 3)
            slotSetRequest(1, g_btlGameOverEyeTimeline.fade1, 255);
        if (sequence->frame > g_btlGameOverEyeTimeline.endFrame) {
            BtlMainStateA *battle = btlGetMainState();
            FUN_003f14a0(battle);
            btlTalkBustUpDestroy();
            holderStopJob2(battle);
            objectJobStop(battle);
            btlUiSessionDestroy(battle);
            if (reinterpret_cast<void *>(g_btlCamera))
                eventCommandClearPending(reinterpret_cast<void *>(g_btlCamera));
            sequence->state = sequence->mode == 2 ? 1 : 3;
            sequence->phase = 0;
        }
        ++sequence->frame;
        break;
    }
    return 0;
}
}

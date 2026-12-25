#include "battle/BtlMainAccess.h"
#include "shard/Shard003E.h"

extern "C" {

typedef struct StepState {
    /* 0x00 */ u32 state;
    /* 0x04 */ u8 unk04[0x10];
    /* 0x14 */ u32 job;
} StepState;

extern s32 pairedAvailabilityGetState(u32 index);
extern void campCommonBgAcquire(void);
extern void campButtonHelpAcquire(void);
extern void commonBgStopChildAndBeginTransition(void);
extern void buttonHelpSetPreset(u32 preset);
extern void scrScriptProcessStartEntry(u32 job, s32 value);
extern s32 scrRunOpcodesStub(u32 job);
extern void campCommonBgRelease(void);
extern void campButtonHelpRelease(void);
extern u32 touchToContinueSplashStep(StepState *step);

/* Step: once both pairedAvailabilityGetState inputs report 3, plays the sound, starts the job and moves on to state 9/10 when it finishes. */
u32 stepStateBattleStart(StepState *step)
{
    u32 result;

    if (pairedAvailabilityGetState(0) == 3 && pairedAvailabilityGetState(1) == 3) {
        campCommonBgAcquire();
        campButtonHelpAcquire();
        commonBgStopChildAndBeginTransition();
        buttonHelpSetPreset(0xAB);
        scrScriptProcessStartEntry(step->job, 0);
        step->state = 8;
        if (scrRunOpcodesStub(step->job) == 2) {
            campCommonBgRelease();
            campButtonHelpRelease();
            if (reinterpret_cast<BtlStateB *>(btlGetMainState())->unk4C80 != 1) {
                step->state = 9;
                result = touchToContinueSplashStep(step);
                return result;
            }
            result = -1;
            step->state = 10;
            return result;
        }
    }
    return 0;
}

} /* extern "C" */

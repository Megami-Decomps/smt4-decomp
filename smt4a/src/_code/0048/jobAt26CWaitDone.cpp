#include "shard/Shard0048.h"
#include "name/nameMain.h"

extern "C" {

typedef struct JobAt26C {
    /* 0x000 */ u8 unk000[0x26C];
    /* 0x26C */ u32 job;
} JobAt26C;

extern s32 scrRunOpcodesStub(u32 job);
extern void buttonHelpSetPreset(u32 preset);

/* Once the job reports 2, switches to state 2 and plays sound 0x97. */
void jobAt26CWaitDone(JobAt26C *obj)
{
    if (scrRunOpcodesStub(obj->job) == 2) {
        stateSetterEnterState(obj, 2);
        buttonHelpSetPreset(0x97);
    }
}

} /* extern "C" */

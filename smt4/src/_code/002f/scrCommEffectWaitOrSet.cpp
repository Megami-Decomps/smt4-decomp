#include "common.h"

struct EffectCommandState {
    u8 unk0000[0x3028]; // 0x0000
    u32 flags;           // 0x3028
};

extern "C" {
extern EffectCommandState* g_btlAux; // declcheck: local (the shared declaration does not compile here or changes this unit)
u32 scrGetArg(u32 index);
s32 btlEffectStateIsWaitEligible(EffectCommandState* state);
void btlActionControllerStartSequence(EffectCommandState* state, s32 first, u32 second);

// Wait for the flagged effect operation, or submit the script's two values.
u32 scrCommEffectWaitOrSet(void)
{
    u32 first = scrGetArg(0);
    u32 second = scrGetArg(1);
    if ((g_btlAux->flags & 0x4000) != 0) {
        if (btlEffectStateIsWaitEligible(g_btlAux) != 0) {
            return 1;
        }
    } else {
        btlActionControllerStartSequence(g_btlAux, (s16)first, (u16)second);
    }
    return 0;
}
}

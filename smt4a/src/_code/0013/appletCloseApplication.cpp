#include "common.h"

extern "C" {

void FUN_0015a5c0(s32 a, s32 b, u32 value);
extern u32 g_appletCloseReason;

/* Calls FUN_0015a5c0(0, 0, g_appletCloseReason). */
void appletCloseApplication(void)
{
    FUN_0015a5c0(0, 0, g_appletCloseReason);
}

} /* extern "C" */

/* The game's applet transition module (both games): the sleep hooks, a list, and one handler with its
 * argument per transition kind. Names are inferred from the code. */
#ifndef SYS_APPLETSLEEPMODULE_H
#define SYS_APPLETSLEEPMODULE_H

#include "common.h"
#include <stddef.h>

/* A registered hook: its list links, and the priority the list is sorted by (lowest first). */
struct AppletSleepHook {
    /* 0x00 */ AppletSleepHook *prev;
    /* 0x04 */ AppletSleepHook *next;
    /* 0x08 */ u8 unk08[8];
    /* 0x10 */ s32 priority;
};

#define APPLET_SLEEP_HANDLER_COUNT 16

struct AppletSleepModuleState {
    explicit AppletSleepModuleState(s64 initialState) : state(initialState) {}
    /* 0x00 */ u8 sleepPending;
    /* 0x04 */ AppletSleepHook *firstHook;
    /* 0x08 */ AppletSleepHook *lastHook;
    /* 0x0C */ u32 handlers[APPLET_SLEEP_HANDLER_COUNT];
    /* 0x4C */ u32 handlerArguments[APPLET_SLEEP_HANDLER_COUNT];
    /* 0x90 */ s64 state;
};
typedef char AppletSleepModuleStateLayoutCheck[
    offsetof(AppletSleepModuleState, firstHook) == 0x04 &&
    offsetof(AppletSleepModuleState, handlers) == 0x0C &&
    offsetof(AppletSleepModuleState, handlerArguments) == 0x4C &&
    sizeof(AppletSleepModuleState) == 0x98 ? 1 : -1];

#endif

/* NON_MATCHING: 6 lines: the module's flag bytes before the events are not defined here, so the two waiting times
 * start its .data (retail keeps them at +0x18, after the two events), and the events' empty destructor is
 * FUN_003573a0 in the image's symbols. */
#include "classes/Obj42cd08.h"
#include "nn/os/CriticalSection.h"
#include "nn/os/WaitTimeSpans.h"

extern "C" {

/* The applet module's sleep and home-button events and its lock, initialised later (FUN_00103ec8). */
Obj42cd08 g_appletSleepQueryEvent;
Obj42cd08 g_appletHomeButtonEvent;
nn::os::CriticalSection g_nnAppletCriticalSection((nn::os::CRITICAL_SECTION_DEFERRED));

} /* extern "C" */

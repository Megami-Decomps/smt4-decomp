/* NON_MATCHING: the file's own words before the thread and event objects are not defined here, so the two waiting
 * times start its .data (retail keeps them at +0x30, after the thread and the event); the handle destructor retail
 * registers for g_asdFileMutex has another name here, and the event's empty destructor is FUN_003573a0 in the
 * image's symbols. */
#include "classes/Obj42cd08.h"
#include "nn/os/Handle.h"
#include "nn/os/Thread.h"
#include "nn/os/WaitTimeSpans.h"

extern "C" {

/* The file loader's worker thread, its list mutex and the event that wakes it. */
NnOsThread g_asdFileThread;
NnOsHandle g_asdFileMutex;
Obj42cd08 g_asdFileEvent;

} /* extern "C" */

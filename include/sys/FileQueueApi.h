#ifndef SYS_FILEQUEUEAPI_H
#define SYS_FILEQUEUEAPI_H
#include "common.h"

struct FileQueue;

extern "C" {
/* Queues the read of `path`/`secondPath` and waits for it; returns the loaded buffer's address (0 on failure)
 * and its size in *transferredBytes. */
u32 fileQueueRequestAndWait(FileQueue *queue, const char *path, const char *secondPath,
                            u32 *transferredBytes, u32 mode, u32 bytes, void *context);
}

#endif

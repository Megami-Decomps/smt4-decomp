#ifndef SYS_STORAGE_SIZE_QUERY_H
#define SYS_STORAGE_SIZE_QUERY_H

#include "common.h"
#include "nn/Result.h"
#include "sys/StorageBlockQuery.h"

extern "C" u32 FUN_0035fd5c(s64 *size, const StorageQueryRequest *request, void *buffer, u32 length);

/* Queries the size through the request service and returns every success as 0. An inline wrapper in
 * retail: each caller tests the returned result again (lsrs/moveq here, then lsrs/movne). */
static __inline u32 queryStorageSize(s64 *size, const StorageQueryContext *context)
{
    StorageQueryRequest request;
    request.unk11 = 1;
    request.parameters = context->parameters;
    u32 result = FUN_0035fd5c(size, &request, context->buffer, context->bufferSize);
    return nnResultIsFailure(result) ? result : 0;
}

#endif

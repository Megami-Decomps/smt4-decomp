#ifndef SYS_STORAGE_SIZE_QUERY_H
#define SYS_STORAGE_SIZE_QUERY_H

#include "common.h"
#include "nn/Result.h"
#include "shard/S3IpcRequest.h"
#include "sys/StorageBlockQuery.h"

extern "C" s32 FUN_00439be4(u64 *size, const IpcParams6 *params, u32 buffer, u32 length);

/* Queries the size through the request service and returns every success as 0. An inline wrapper in
 * retail: each caller tests the returned result again (lsrs/moveq here, then lsrs/movne). */
static __inline s32 queryStorageSize(u64 *size, const StorageQueryContext *context)
{
    StorageQueryRequest request;
    request.unk11 = 1;
    request.parameters = context->parameters;
    s32 result = FUN_00439be4(size, reinterpret_cast<const IpcParams6 *>(&request), reinterpret_cast<u32>(context->buffer),
                                 context->bufferSize);
    return nnResultIsFailure(result) ? result : 0;
}

#endif

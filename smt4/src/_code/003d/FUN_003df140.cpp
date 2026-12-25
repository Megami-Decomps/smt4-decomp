/* NON_MATCHING: 8 lines; twin of smt4a FUN_004fffc0 and FUN_00500788: the zero high words of the rounding mask and the divisor are in r6,
 * retail keeps them in ip. */
#include "classes/WindowStatus.h"
#include "sys/StorageSizeQuery.h"
#include "nn/math/MathArithmetic.h"
#include "shard/W6_W6Match2_LongDivision.h"
extern "C" {

/* Queries the storage size and reports the number of 128 KiB blocks on success. */
WindowStatusResult FUN_003df140(const StorageQueryContext *const *context, u32 *blocks)
{
    enum { BLOCK_SIZE = 128 * 1024 };
    u32 status;
    /* The query's address-taken size ends before the result is built: retail tail-calls its constructor. */
    {
        s64 size;
        u32 result = queryStorageSize(&size, *context);
        if (nnResultIsFailure(result)) {
            status = result;
        } else {
            *blocks = (u32)ll_sdiv(nn::math::RoundUp(size, BLOCK_SIZE), BLOCK_SIZE).quotient;
            status = 0;
        }
    }
    return WindowStatusResult(status);
}

} /* extern "C" */

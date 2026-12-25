/* NON_MATCHING: retail tests the flag in the result register and ends in a branch to the next instruction. */
#include "nn/Result.h"

extern "C" {

nn::Result FUN_003521c8(u8 *flag, u32 kind, u64 titleId);

/* Asks FUN_003521c8 about the title: "not found" is success, a set flag is an error. */
u32 FUN_00352f50(u64 titleId)
{
    u8 flag;
    nn::Result result = FUN_003521c8(&flag, 1, titleId);
    if (result == 0xD8A083FA) {
        return 0;
    }
    if (nnResultIsFailure(result)) {
        return result;
    }
    if (flag != 0) {
        return 0xE0A13899;
    }
    return 0;
}

} /* extern "C" */

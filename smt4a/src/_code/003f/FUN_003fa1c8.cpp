/* NON_MATCHING: 39 lines: block order and the early finish(NULL) now match; retail does not hoist the constant 9
 * (only 1, in r5), stores the result before the flags in each finish, and shares one return between the arms. */
#include "network/DataStore/DataStoreMain.h"
#include "nn/Result.h"
#include "network/Common/CTRNetInit.h"

extern "C" {

void _ZN18OnlineResultRecordaSERKS_(DataStoreWordTriple *dest, const DataStoreWordTriple *source);
s32 _ZNK18OnlineResultRecord7isValidEv(const DataStoreWordTriple *header);
void *FUN_00111800(DataStoreWordTriple *header);
void *FUN_00442218(s32 *result);

/* Polls the pending request: when it is done, takes its header and result and moves on. */
s32 FUN_003fa1c8(DataStoreWork *work)
{
    if (FUN_00432acc() == 0) {
        work->finish(NULL);
        return 1;
    }
    if (work->transfer.request == NULL || !work->transfer.request->isDone())
        return 0;
    _ZN18OnlineResultRecordaSERKS_(&work->header, work->transfer.request->getHeader());
    if (_ZNK18OnlineResultRecord7isValidEv(&work->header)) {
        work->advance(7, work->transfer.link->value);
        return 1;
    }
    s32 error = *work->transfer.request->getResult();
    void *object = work->transfer.request->getResultObject();
    if (object == NULL) {
        if (!nnResultIsSuccess(error)) {
            object = FUN_00442218(&error);
        } else {
            object = FUN_00111800(&work->header);
        }
    }
    work->finish(object);
    return 1;
}

} /* extern "C" */

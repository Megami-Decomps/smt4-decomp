/* The CEC message box's file (Apocalypse): its requests to the CEC service, its locks and its state flags. The box's other
 * functions that use these variables (FUN_0042d798, FUN_0042ed58, the constructor) are not rewritten yet. */
#include "nn/cec/MessageBoxCache.h"
#include "nn/os/CriticalSection.h"
#include "nn/Result.h"
#include "AsdSDK/AsdMemUtil.h"
#include "shard/W6_W6Match1_CriticalSection.h"

extern "C" {
void FUN_0042d3d8(s32 enabled, s32 options);
nn::Result FUN_0042fcc0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
nn::Result FUN_0042feb4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
nn::Result FUN_0043080c(u32 a, u32 b, u32 c, u32 d, u32 e);
nn::Result FUN_00430894(u32 a, u32 b, u32 c, u32 d, u32 e);
nn::Result FUN_00430858(u32 a, u32 b, u32 c, u32 d);
nn::Result FUN_00430358(u32 a, u32 b, u32 c, u32 d);
nn::Result FUN_0042fd64(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
nn::Result FUN_0042fdcc(u32 a, u32 b, u32 c, u32 d, u32 e);
u32 nn_cec_CTR_MessageBox_WriteBoxInfo(MessageBox *box, s32 kind, const void *header, const void *data);
u32 nn_cec_CTR_MessageBox_WriteMessageBoxInfo(MessageBox *box);
nn::Result FUN_00501c20(MessageBox *box);
void FUN_00430e58(u32 handle);
void FUN_0042d5b4(s32 request);
}

/* The error a request returns until the CEC service has been started. */
#define CEC_RESULT_NOT_INITIALIZED 0xc8a10bf0

static u8 g_cecBoxOpen = 0;
static u8 g_cecBoxServiceStarted = 0;
static u8 g_cecBoxAvailable = 0;
static u8 g_cecBoxInboxOwned = 0;  /* the inbox's message data is the box's to free */
static u8 g_cecBoxOutboxOwned = 0;
static nn::os::CriticalSection g_cecBoxCriticalSection;
static nn::os::CriticalSection g_cecBoxDataCriticalSection;

extern "C" {

/* NON_MATCHING: frame and stores match; callee-saved registers are permuted (retail: preserveOpen r7, section r6, flags r8,
 * zero r5, state section r9; retail loads the section's address into r6 and copies it to r0, this build the reverse). */
void FUN_0042e870(MessageBox *box, s32 preserveOpen)
{
    union IndexHeader { u32 words[8]; u16 signature; };
    struct ResetView {
        MessageBox prefix;
        u8 unk1E0[0x1C];
        IndexHeader inbox;
        u8 inboxData[0x18C];
        u32 inboxHandle;
        IndexHeader outbox;
        u8 outboxData[0x18C];
        u32 outboxHandle;
        union { u32 words[2]; u16 signature; } message;
        u8 messageData[0x318];
    };
    typedef char ResetViewOffsetsCheck[offsetof(ResetView, inbox) == 0x1FC &&
        offsetof(ResetView, outbox) == 0x3AC && offsetof(ResetView, message) == 0x55C ? 1 : -1];
    ResetView *work = reinterpret_cast<ResetView *>(box);
    ScopedCriticalLock lock(static_cast<void *>(&g_cecBoxCriticalSection));
    if (preserveOpen == 0) {
        if (box->id != 0) {
            if (box->unk008[2])
                nn_cec_CTR_MessageBox_WriteBoxInfo(box, 0, &work->inbox, work->inboxData);
            if (box->unk008[3])
                nn_cec_CTR_MessageBox_WriteBoxInfo(box, 1, &work->outbox, work->outboxData);
            if (g_cecBoxOpen) {
                u32 result;
                box->vtbl->read(box, box->id, 0x96, 0x14, &result);
                nn_cec_CTR_MessageBox_WriteMessageBoxInfo(box);
            }
        }
        box->vtbl->closeBox(box, box->id, 0, 0, 5);
    }
    box->id = 0;
    for (s32 index = 0; index < 8; ++index)
        work->inbox.words[index] = 0;
    for (s32 index = 0; index < 8; ++index)
        work->outbox.words[index] = 0;
    sysMemClear(work->inboxData, sizeof(work->inboxData));
    sysMemClear(work->outboxData, sizeof(work->outboxData));
    work->message.words[0] = 0;
    work->message.words[1] = 0;
    sysMemClear(work->messageData, sizeof(work->messageData));
    {
        ScopedCriticalLock stateLock(static_cast<void *>(&g_cecBoxDataCriticalSection));
        if (g_cecBoxInboxOwned) {
            FUN_00430e58(work->inboxHandle);
            g_cecBoxInboxOwned = 0;
        }
    }
    {
        ScopedCriticalLock stateLock(static_cast<void *>(&g_cecBoxDataCriticalSection));
        if (g_cecBoxOutboxOwned) {
            FUN_00430e58(work->outboxHandle);
            g_cecBoxOutboxOwned = 0;
        }
    }
    work->inbox.signature = 0x6262;
    work->outbox.signature = 0x6262;
    work->message.signature = 0x6767;
    if (preserveOpen == 0) {
        FUN_0042d5b4(0);
        g_cecBoxServiceStarted = 0;
    }
    g_cecBoxOpen = 0;
}

/* NON_MATCHING: the calls and stores match; retail keeps a second zero for the result (r7) beside the stored one (r8). */
nn::Result FUN_0042fa08(MessageBox *box)
{
    CecMessageBoxOpenView *view = reinterpret_cast<CecMessageBoxOpenView *>(box);
    view->id = 0;
    nn::Result result = 0;
    if (g_cecBoxOpen) {
        FUN_0042e870(box, 0);
    }
    {
        ScopedCriticalLock lock(reinterpret_cast<CriticalSection *>(&g_cecBoxDataCriticalSection));
        if (g_cecBoxInboxOwned) {
            FUN_00430e58(view->inbox.capacity);
            g_cecBoxInboxOwned = 0;
        }
    }
    {
        ScopedCriticalLock lock(reinterpret_cast<CriticalSection *>(&g_cecBoxDataCriticalSection));
        if (g_cecBoxOutboxOwned) {
            FUN_00430e58(view->outbox.capacity);
            g_cecBoxOutboxOwned = 0;
        }
    }
    if (g_cecBoxServiceStarted) {
        FUN_0042d5b4(0);
        g_cecBoxServiceStarted = 0;
    }
    if (view->unk008[0]) {
        view->unk008[0] = 0;
    }
    return result;
}

typedef u32 (*CecMessageBoxQuery)(MessageBox *box, u8 *value, s32 a, s32 kind, u32 b, u32 c);

/* NON_MATCHING: the exits are laid out differently and retail tests the availability flag as `1 + (result >> 31)`. */
nn::Result FUN_0042f79c(MessageBox *box)
{
    u8 value;
    CecMessageBoxQuery *query = reinterpret_cast<CecMessageBoxQuery *>(&box->vtbl->unk28[4]);
    nn::Result result = (*query)(box, &value, 1, 2, 0, 0);
    if (nnResultIsFailure(result)) {
        return result;
    }
    if (!value) {
        return 0xe0a1086c;
    }
    query = reinterpret_cast<CecMessageBoxQuery *>(&box->vtbl->unk28[4]);
    result = (*query)(box, &value, 1, 3, 0, 0);
    if (nnResultIsFailure(result)) {
        return result;
    }
    if (value) {
        return 0xe0a1086d;
    }
    if (!g_cecBoxAvailable) {
        result = FUN_00501c20(box);
        g_cecBoxAvailable = !nnResultIsFailure(result);
    }
    if (g_cecBoxAvailable) {
        return 0;
    }
    if (result == nn::Result(0xc8610bf3)) {
        return result;
    }
    return 0xe0a1086c;
}

/* The requests: each starts the CEC service and repeats itself when the service was not running. */
nn::Result FUN_0042ea6c(MessageBox *box, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g)
{
    nn::Result result = FUN_0042fcc0(a, b, c, d, e, f, g);
    if ((s32)(result & 0x80000000) < 0 && result == nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
        result = FUN_0042fcc0(a, b, c, d, e, f, g);
    }
    return result;
}

nn::Result FUN_0042f87c(MessageBox *box, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g)
{
    nn::Result result = FUN_0042feb4(a, b, c, d, e, f, g);
    if ((s32)(result & 0x80000000) < 0 && result == nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
        result = FUN_0042feb4(a, b, c, d, e, f, g);
    }
    return result;
}

nn::Result FUN_0042f90c(MessageBox *box, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    nn::Result result = FUN_0043080c(a, b, c, d, e);
    if ((s32)(result & 0x80000000) < 0 && result == nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
        result = FUN_0043080c(a, b, c, d, e);
    }
    return result;
}

nn::Result FUN_0042f990(MessageBox *box, u32 a, u32 b, u32 c, u32 d)
{
    nn::Result result = FUN_00430858(a, b, c, d);
    if ((s32)(result & 0x80000000) < 0 && result == nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
        result = FUN_00430858(a, b, c, d);
    }
    return result;
}

/* As above, up to three times. */
nn::Result FUN_00501a9c(MessageBox *box, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    nn::Result result;
    for (s32 tries = 0; tries < 3; tries++) {
        result = FUN_0042fd64(a, b, c, d, e, f);
        if (result != nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
            break;
        }
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
    }
    return result;
}

nn::Result FUN_00501b14(MessageBox *box, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    nn::Result result;
    for (s32 tries = 0; tries < 3; tries++) {
        result = FUN_0042fdcc(a, b, c, d, e);
        if (result != nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
            break;
        }
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
    }
    return result;
}

nn::Result FUN_00501cf0(MessageBox *box, u32 a, u32 b, u32 c, u32 d)
{
    nn::Result result;
    for (s32 tries = 0; tries < 3; tries++) {
        result = FUN_00430358(a, b, c, d);
        if ((s32)(result & 0x80000000) >= 0 || tries >= 2) {
            break;
        }
        if (result != nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
            break;
        }
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
    }
    return result;
}

nn::Result FUN_00501d70(MessageBox *box, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    nn::Result result = FUN_00430894(a, b, c, d, e);
    if ((s32)(result & 0x80000000) < 0 && result == nn::Result(CEC_RESULT_NOT_INITIALIZED)) {
        FUN_0042d3d8(1, 0);
        g_cecBoxServiceStarted = 1;
        result = FUN_00430894(a, b, c, d, e);
    }
    return result;
}

} /* extern "C" */

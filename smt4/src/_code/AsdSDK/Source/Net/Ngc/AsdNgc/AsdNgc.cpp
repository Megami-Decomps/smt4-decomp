/* AsdSDK/Source/Net/Ngc/AsdNgc.cpp: the bad-word check on player-entered text (nn::ngc). */
#include "AsdSDK/Source/Net/Ngc/AsdNgc.h"
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "nn/os/WaitTimeSpans.h"
#include "sys/NgWord.h"

extern "C" {
void nn_cfg_CTR_Initialize(void);
s32 FUN_0035edac(Obj420fa4 *scanner, u32 *results, s32 mode, u32 *words, u32 wordCount);
}

static void *g_asdNgcBuffer = NULL; /* the library's 64 KB work buffer */
AsdNgc g_asdNgc;

extern "C" {

/* Brings up nn::ngc with a 64 KB work buffer; returns 1 when the bad-word check is usable. */
s32 asdNgcInit(void)
{
    s32 ready = 0;

    nn_cfg_CTR_Initialize();
    asdDebugTrace("c:\\SMT4\\XRD686\\sdds4\\Patch\\AsdSDK\\Source\\Net\\Ngc\\AsdNgc.cpp", 93);
    g_asdNgcBuffer = asdMemAlloc(0x100, 0x100, 0, 0x10000, 1);
    if ((s32)(asdNgcSetWorkBuffer(&g_asdNgc.scanner, (u8 *)g_asdNgcBuffer) &
              0x80000000) >= 0 &&
        g_asdNgc.scanner.Obj420fa4::vfunc08() != 0) {
        ready = 1;
        g_asdNgc.flags |= ASD_NGC_READY;
        return ready;
    }
    return ready;
}

/* NON_MATCHING: only registers differ: in the last copy loop retail keeps the byte offset in r6 and the copied word in
 * ip/r3, the build the other way round. */
/* Checks up to 16 words for bad words. Returns the per-word result array (nonzero entries are
 * flagged), or NULL when the module is not ready, there are no words, or the library failed. */
u32 *asdNgcCheckWords(const u32 *words, s32 count)
{
    u32 results[ASD_NGC_MAX_WORDS];
    s32 i;
    s32 n;

    if ((g_asdNgc.flags & ASD_NGC_READY) == 0) {
        return NULL;
    }

    g_asdNgc.words = words;
    g_asdNgc.unk10d4 = 0;
    g_asdNgc.unk10d8 = 0;
    g_asdNgc.wordCount = count;
    g_asdNgc.capacity = ASD_NGC_MAX_WORDS;
    if (count > ASD_NGC_MAX_WORDS) {
        n = ASD_NGC_MAX_WORDS;
    } else {
        s32 unused = ASD_NGC_MAX_WORDS - count;
        n = ASD_NGC_MAX_WORDS - unused;
        if (n == 0) {
            return NULL;
        }
    }

    for (i = 0; i < ASD_NGC_MAX_WORDS; i++) {
        results[i] = 0;
    }
    for (i = 0; i < ASD_NGC_MAX_WORDS; i++) {
        g_asdNgc.result[i] = 0;
    }
    for (i = 0; i < n; i++) {
        g_asdNgc.input[i] = g_asdNgc.words[i];
    }

    if ((s32)(FUN_0035edac(&g_asdNgc.scanner, results, 1, g_asdNgc.input, n) & 0x80000000) < 0) {
        g_asdNgc.status |= ASD_NGC_FAILED;
        return NULL;
    }
    for (i = 0; i < n; i++) {
        if (results[i] != 0) {
            g_asdNgc.status |= ASD_NGC_FLAGGED;
            g_asdNgc.result[i] = results[i];
        }
    }
    g_asdNgc.status |= ASD_NGC_CHECKED;
    return g_asdNgc.result;
}

} /* extern "C" */

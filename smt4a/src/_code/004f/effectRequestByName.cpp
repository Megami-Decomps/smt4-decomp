/* NON_MATCHING: the request-id store uses a different register and the basename lookup's two arguments are prepared in reverse order. */
#include "runtime/Stdio.h"
#include "shard/Shard004F.h"
#include <stddef.h>
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"
#include "gamedata/GameDataAccess.h"
#include "runtime/String.h"

struct EffectFileState {
    u8 cacheIndex;
    u8 unk01[3];
    void *file;
    char fileName[0x80];
    u8 flags;
};

struct EffectFileView {
    State339C base;
    u8 unk33a8[0x1e4];
    EffectFileState effect; /* 0x358c */
};

typedef char EffectFileLayoutCheck[offsetof(EffectFileView, effect) == 0x358c &&
    offsetof(EffectFileState, fileName) == 8 &&
    offsetof(EffectFileState, flags) == 0x88 ? 1 : -1];

extern "C" {
void asdMemFree(void *);
char *libc_strcpy(char *output, const char *input);
void sysMemClear(void *memory, u32 size);
extern const char DAT_005284c0[];

/* The loaders' fileNameFromPath (battle/BtlEffectLoad.h), `static __inline` here: the header's plain `static`
 * form builds this function worse (20 lines against 6). Twin of the copy in smt4 effectRequestByName. */
static __inline const char *fileNameFromPath(const char *path)
{
    const char *separator = libc_strrchr(path, '/');
    return separator + 1;
}

/* Reset the effect file state and load a named effect unless it is already cached. */
u32 effectRequestByName(EffectFileView *view, const char *name)
{
    view->base.flags &= ~0x10000;
    view->base.flags &= ~0x20000;
    EffectFileState *state = &view->effect;
    state->cacheIndex = 0xff;
    sysMemClear(view->effect.fileName, 0x80);
    if (state->file != NULL) {
        asdMemFree(state->file);
        state->file = NULL;
    }
    state->flags = 0;
    char path[64] = {0};
    char formattedPath[128];
    sysMemClear(formattedPath, 0x80);
    __2sprintf(formattedPath, DAT_005284c0, name);
    libc_strcpy(path, formattedPath);
    char *fullPath = path;
    libc_strcpy(state->fileName, fileNameFromPath(fullPath));
    if (findRecordByKey(state->fileName) == 0xff) {
        asdLoadFileAsyncSimple(fullPath, (u32 *)&state->file, 1);
        state->flags |= 1;
    }
    return 1;
}
}

/* NON_MATCHING: 34 lines: the slots are BtlEffectFileSlot and the path handling is the sibling loaders' (FUN_003dbb40,
 * btlEffectLoadTransitionFiles); retail keeps the formatted buffer's address in sl and the effect name's in r6
 * (the build forms them at each use), keeps 124 in fp, and spills the battle state to [sp, #256] in a 292-byte frame. */
#include "runtime/Stdio.h"
#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match6_ActionController.h"
#include "code/Code0033.h"
#include "battle/BtlEffectLoad.h"

extern "C" {
char *libc_strcpy(char *destination, const char *source);
void memClear(void *destination, u32 size);
void asdMemFree(void *memory);
u32 keyedRecordFindByName(const char *name);
void asdLoadFileAsyncSimple(const char *path, void **destination, s32 flags);
extern const char DAT_004008c4[];

/* Gets the final component of an effect path, which always includes a directory. */
/* Resolve each sequence effect's file name and request uncached files asynchronously. */
u32 btlLoadSequenceEffects(ActionController *controller)
{
    struct EffectDescriptor { u32 id, unk04; };
    struct SequenceEffectView {
        u8 prefix[0x7c];
        EffectDescriptor effects[3];
    };
    // The loading slots extend beyond the canonical action-controller prefix.
    struct ControllerLoadView {
        u8 prefix[0x3070];
        BtlEffectFileSlot effects[3];
    };
    BtlMainState *state = btlGetMainState();
    ControllerLoadView *loads = reinterpret_cast<ControllerLoadView *>(controller);
    for (s32 index = 0; index < 3; ++index) {
        char effectName[16] = {};
        const char *description = reinterpret_cast<const char *>(FUN_003397b8(state,
            reinterpret_cast<SequenceEffectView *>(controller->sequence)->effects[index].id));
        libc_strcpy(effectName, description + 4);
        BtlEffectFileSlot *load = &loads->effects[index];
        load->handle = 0xff;
        memClear(load->name, sizeof(load->name));
        if (load->file != NULL) {
            asdMemFree(load->file);
            load->file = NULL;
        }
        load->flags = 0;
        char path[128];
        char formatted[128];
        memClear(path, sizeof(path));
        memClear(formatted, sizeof(formatted));
        __2sprintf(formatted, DAT_004008c4, effectName);
        libc_strcpy(path, formatted);
        char *fullPath = path;
        libc_strcpy(load->name, fileNameFromPath(fullPath));
        if (keyedRecordFindByName(load->name) == 0xff) {
            asdLoadFileAsyncSimple(fullPath, &load->file, 0);
            load->flags |= 1;
        }
    }
    return 1;
}
}

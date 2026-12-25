/* NON_MATCHING: 22 lines: retail keeps the formatted buffer's address (sp+128) in fp for the strcpy (a ninth
 * saved register, 260-byte frame) and computes the effect-name pointer before clearing `formatted`. */
#include "common.h"
#include "runtime/Stdio.h"
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"
#include "gamedata/GameDataAccess.h"
#include "battle/BtlEffectLoad.h"

struct AssistEffectSlot {
    u8 index;
    u8 unk01[3];
    void *data;
    char name[128];
    u8 flags;
    u8 unk89[3];
};
struct AssistEffectOwner { u8 unk0000[0x3284]; AssistEffectSlot slots[2]; };
extern "C" {
extern const char DAT_00528480[2][32];
extern const char DAT_005284c0[];
void sysMemClear(void *memory, u32 size);
void asdMemFree(void *memory);
char *libc_strcpy(char *output, const char *input);

/* Reads the last path component, like btlLoadDefaultNiyariEffect and IV's effect-slot loader. */
// Reset the two assist-effect slots and asynchronously load resources absent from the effect cache.
u32 FUN_004f9c40(AssistEffectOwner *owner)
{
    char path[128];
    char formatted[128];
    for (s32 i = 0; i < 2; ++i) {
        AssistEffectSlot *slot = &owner->slots[i];
        slot->index = 0xff;
        sysMemClear(slot->name, sizeof(slot->name));
        if (slot->data) {
            asdMemFree(slot->data);
            slot->data = NULL;
        }
        slot->flags = 0;
        sysMemClear(path, sizeof(path));
        sysMemClear(formatted, sizeof(formatted));
        __2sprintf(formatted, DAT_005284c0, DAT_00528480[i]);
        libc_strcpy(path, formatted);
        char *fullPath = path;
        libc_strcpy(slot->name, fileNameFromPath(fullPath));
        if (findRecordByKey(slot->name) == 0xff) {
            asdLoadFileAsyncSimple(fullPath, reinterpret_cast<u32 *>(&slot->data), 1);
            slot->flags |= 1;
        }
    }
    return 1;
}
}

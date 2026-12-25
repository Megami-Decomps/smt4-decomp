/* NON_MATCHING: 22 lines: retail keeps the formatted buffer's address (sp+128) in fp for the strcpy (a ninth
 * saved register, 260-byte frame) and computes the effect-name pointer before clearing `formatted`. */
#include "runtime/Stdio.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match1_BattleVersionResources.h"
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"
#include "gamedata/GameDataAccess.h"
#include "battle/BtlEffectLoad.h"

struct AuxiliaryResourceView {
    u8 unk0000[0x2E20];
    BattleVersionResourceSlot slots[4];
};

extern "C" {
extern const char DAT_00528380[][32];
extern const char DAT_005284c0[];
void* sysMemClear(void* destination, u32 size);
void asdMemFree(void* memory);
char* libc_strcpy(char* destination, const char* source);

/* Reads the last path component, like btlLoadDefaultNiyariEffect and IV's effect-slot loader. */
// Reset the auxiliary effect slots and enqueue uncached files from the fixed effect-name table.
u32 btlEffectLoadTransitionFiles(BtlAuxA* auxiliary)
{
    AuxiliaryResourceView* resources = reinterpret_cast<AuxiliaryResourceView*>(auxiliary);
    char path[128];
    char formatted[128];
    for (s32 index = 0; index < 4; ++index) {
        BattleVersionResourceSlot* slot = &resources->slots[index];
        slot->state = 0xFF;
        sysMemClear(slot->name, sizeof(slot->name));
        if (slot->data) {
            asdMemFree(slot->data);
            slot->data = NULL;
        }
        slot->readiness.flags = 0;
        sysMemClear(path, sizeof(path));
        sysMemClear(formatted, sizeof(formatted));
        __2sprintf(formatted, DAT_005284c0, DAT_00528380[index]);
        libc_strcpy(path, formatted);
        char *fullPath = path;
        libc_strcpy(slot->name, fileNameFromPath(fullPath));
        if (findRecordByKey(slot->name) == 0xFF) {
            asdLoadFileAsyncSimple(fullPath, reinterpret_cast<u32 *>(&slot->data), 1);
            slot->readiness.flags |= 1;
        }
    }
    return 1;
}
}

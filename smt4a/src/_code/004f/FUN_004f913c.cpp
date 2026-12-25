/* NON_MATCHING: 45 lines. Retail's frame is 292 bytes (276 here): it spills the battle state to sp+256 and puts the
 * name at sp+264, hoists the preset table offset 124 into fp (`add r1, fp, index, lsl #3`), and keeps the name and
 * formatted-path addresses in r6/sl. */
#include "runtime/Stdio.h"
#include "battle/BtlMainAccess.h"
#include "battle/BattleMovementEffects.h"
#include "gfx/RangeAnimationSelection.h"
#include "gamedata/GameDataAccess.h"
#include "battle/BtlEffectLoad.h"

namespace {
struct BattleEffectNameRecord { u32 id; char name[1]; };
}
extern "C" {
BattleEffectNameRecord *FUN_003f01d0(void *battle, u32 id);
char *libc_strcpy(char *destination, const char *source);
void sysMemClear(void *memory, u32 size);
void asdMemFree(void *memory);
void asdLoadFileAsyncSimple(const char *path, char **output, u32 flags);
extern const char DAT_005284c0[];

/* Reads the last path component, like the default effect loader. */
// Prepare the three movement-effect files, loading only resources absent from the effect cache.
u32 FUN_004f913c(RangeAnimationOwner *owner)
{
    // Both effect metadata and resource slots extend past the documented animation prefixes.
    struct EffectPresetView {
        u8 unk00[0x7c];
        struct { u32 id; u32 unk04; } effects[3];
    };
    struct EffectOwnerView {
        u8 unk0000[0x33e4];
        BattleMovementEffectResource effects[3];
    };
    typedef char EffectViewOffsetCheck[offsetof(EffectPresetView, effects) == 0x7c && offsetof(EffectOwnerView, effects) == 0x33e4 ? 1 : -1];
    void *battle = static_cast<void *>(btlGetMainState());
    char path[128];
    char formatted[128];
    for (s32 index = 0; index < 3; ++index) {
        char name[16] = {0};
        const EffectPresetView *presets = reinterpret_cast<const EffectPresetView *>(owner->animation.presets);
        const BattleEffectNameRecord *record = FUN_003f01d0(battle, presets->effects[index].id);
        libc_strcpy(name, record->name);
        BattleMovementEffectResource *resource = &reinterpret_cast<EffectOwnerView *>(owner)->effects[index];
        resource->id = 0xff;
        sysMemClear(resource->key, sizeof(resource->key));
        if (resource->file) {
            asdMemFree(resource->file);
            resource->file = NULL;
        }
        resource->flags = 0;
        sysMemClear(path, sizeof(path));
        sysMemClear(formatted, sizeof(formatted));
        __2sprintf(formatted, DAT_005284c0, name);
        libc_strcpy(path, formatted);
        char *fullPath = path;
        libc_strcpy(resource->key, fileNameFromPath(fullPath));
        if (findRecordByKey(resource->key) == 0xff) {
            asdLoadFileAsyncSimple(fullPath, &resource->file, 1);
            resource->flags |= 1;
        }
    }
    return 1;
}
}

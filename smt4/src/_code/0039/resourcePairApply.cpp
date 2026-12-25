#include "common.h"

/* An entry of the 14-entry table: an id and two optional resources with their parameters. */
struct ResourcePairEntry {
    /* 0x00 */ u16 id;
    /* 0x02 */ u8 unk02[0xa];
    /* 0x0C */ void *first;
    /* 0x10 */ u16 firstParam;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ void *second;
    /* 0x18 */ u16 secondParam;
    /* 0x1A */ u8 unk1a[2];
};

extern "C" {
extern ResourcePairEntry g_btlActionResourceTable[14];
s32 jyoucyuGetTableEntry(u32 index);
void btlQueueKeyedScalarReflectAction(u32 param, u32 target, void *resource, s32 slot, s32 arg4, s32 arg5, s32 arg6); // declcheck: local (the shared declaration does not compile here or changes this unit)

static __inline ResourcePairEntry *findResourcePair(u32 id)
{
    s32 i;

    for (i = 0; i < 14; i++) {
        ResourcePairEntry *entry = &g_btlActionResourceTable[i];
        if (entry->id == id) {
            return entry;
        }
    }
    return NULL;
}

/* Applies both resources of the table entry `id` (slots 0 and 1) to `target`. */
u32 resourcePairApply(u32 id, u32 target)
{
    if (jyoucyuGetTableEntry(1) == 0) {
        ResourcePairEntry *entry = findResourcePair(id);
        if (entry != NULL) {
            if (entry->first != NULL) {
                btlQueueKeyedScalarReflectAction(entry->firstParam, target, entry->first, 0, 1, 0, 0);
            }
            if (entry->second != NULL) {
                btlQueueKeyedScalarReflectAction(entry->secondParam, target, entry->second, 1, 1, 0, 0);
            }
        }
    }
    return 0;
}

} /* extern "C" */

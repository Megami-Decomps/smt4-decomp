/* NON_MATCHING: 4 lines, two symbol names: the element constructors (empty functions) are FUN_00346af4 and
 * FUN_00346af0 in the image's symbols. */
#include "gfx/ModelGroups.h"

/* The pointer to the live groups, and the -1 the SDK's waiting-time header stores after it in every file. */
struct ModelGroupsState {
    explicit ModelGroupsState(s64 waitForever) : waitForever(waitForever) {}
    /* 0x00 */ ModelGroups *groups;
    /* 0x08 */ s64 waitForever;
};
struct ModelGroupsCounters {
    ModelGroupsCounters(u32 first, u32 second) : first(first), second(second) {}
    /* 0x00 */ u32 first;
    /* 0x04 */ u32 second;
};

/* The groups' storage as their file constructs it (gfx/ModelGroups.h names the fields): both element types have
 * empty out-of-line constructors. */
struct ModelGroupEntryStorage {
    ModelGroupEntryStorage();
    u8 unk00[0x44];
};
struct ModelGroupSlotStorage {
    ModelGroupSlotStorage();
    u8 unk00[0x2c];
};
struct ModelGroupsStorage {
    /* 0x0000 */ u8 unk0000[0x14];
    /* 0x0014 */ ModelGroupEntryStorage records[64];
    /* 0x1114 */ ModelGroupSlotStorage primary[9];
    /* 0x12A0 */ ModelGroupSlotStorage secondary[3];
};
typedef char ModelGroupsStorageSizeCheck[sizeof(ModelGroupsStorage) == sizeof(ModelGroups) ? 1 : -1];

extern "C" {

/* The file's static initialiser constructs these. */
ModelGroupsState g_modelGroups(-1);
ModelGroupsCounters DAT_00447e20(0, 0);
ModelGroupsStorage DAT_004b7648;

} /* extern "C" */

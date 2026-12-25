/* NON_MATCHING: the initialiser starts 12 bytes before this unit (0x3f1808 loads 0x434178 and the two -1 words), and
 * the two element constructors are animationInitializeUnitScale and entryResetUnset in the image's symbols; the
 * rest of the code is retail's. */
#include "common.h"

/* The module's first words, and the -1 the SDK's waiting-time header stores after them in every file. */
struct EntryModuleState {
    explicit EntryModuleState(s64 waitForever) : waitForever(waitForever) {}
    /* 0x00 */ u32 unk00[2];
    /* 0x08 */ s64 waitForever;
};
struct EntryModuleCounters {
    EntryModuleCounters(u32 first, u32 second) : first(first), second(second) {}
    /* 0x00 */ u32 first;
    /* 0x04 */ u32 second;
};

/* The element types, both with out-of-line constructors. */
struct EntryUnitScale {
    EntryUnitScale();
    u8 unk00[0x14];
};
struct EntryUnsetState {
    EntryUnsetState();
    u8 unk00[0x20];
};

struct EntryPosition {
    EntryPosition(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
};
struct EntryAnimations {
    EntryAnimations() : enabledA(1), state(0), enabledB(1), enabledC(1) {}
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ u32 state;
    /* 0x1C */ u32 enabledA;
    /* 0x20 */ u32 enabledB;
    /* 0x24 */ u32 enabledC;
    /* 0x28 */ EntryUnitScale scales[10];
};

extern "C" {

/* The file's static initialiser constructs these. */
EntryModuleState DAT_00434178(-1);
EntryModuleCounters DAT_00434188(0, 0);
EntryPosition DAT_00490e4c(0.0f, 0.0f, 0.0f);
EntryAnimations DAT_00490e58;
EntryUnsetState DAT_00490f48[150];
EntryUnsetState DAT_00492258[150];

} /* extern "C" */

/* NON_MATCHING: retail clears the two f32 settings as words (the build loads 0.0f into s0) and stores the vtable after
 * loading the flag. */
#include "classes/Obj421a58.h"

/* Clears the active channels and releases the work buffer. */
Obj421a58::~Obj421a58()
{
    clearChannels();
    if (unk1c != 0) {
        unk1c = 0;
    }
}

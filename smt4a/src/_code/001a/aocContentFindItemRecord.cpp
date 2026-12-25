#include "common.h"
#include "addon/AocSystemA.h"

/* A record of section 0 of data table 8, keyed by the u16 at 0x20. */
struct AocItemRecord {
    /* 0x00 */ u8 unk00[0x20];
    /* 0x20 */ u16 id;
    /* 0x22 */ u8 unk22[6];
};

extern "C" {

/* The add-on content's section-0 record `id`, or NULL. */
void *aocContentFindItemRecord(AocSystemA *system, u32 id)
{
    for (s32 i = 0; i < system->table08[0].count; i++) {
        if (((AocItemRecord *)system->table08[0].records)[i].id == id) {
            return &((AocItemRecord *)system->table08[0].records)[i];
        }
    }
    return NULL;
}

} /* extern "C" */

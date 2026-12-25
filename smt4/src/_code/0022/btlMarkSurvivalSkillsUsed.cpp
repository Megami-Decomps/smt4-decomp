#include "battle/BtlMainAccess.h"
#include "battle/BtlEntryLookup.h"
#include "common.h"
#include "battle/BtlEntryLookup.h"

extern "C" {

int FUN_00337900(void *state, BtlEntry *entry, s32 kind);

/* Records the survival skills the entry has used: its flag bits 0x2000 (kind 1) and 0x4000 (kind 2). */
void btlMarkSurvivalSkillsUsed(u32 id)
{
    BtlEntry *entry = btlMainFindEntryByListedId(btlGetMainState(), id);

    if (entry->flags & 0x2000) {
        FUN_00337900(btlGetMainState(), entry, 1);
    }
    if (entry->flags & 0x4000) {
        FUN_00337900(btlGetMainState(), entry, 2);
    }
}

} /* extern "C" */

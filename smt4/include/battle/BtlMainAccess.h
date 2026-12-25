#pragma once
#include "battle/btlMain.h"
#include "battle/BtlEntry.h"
#include "shard/W4_W4Match2_BtlUnits.h"
#include <stddef.h>

extern "C" {

/* The battle's state block. */
BtlMainState *btlGetMainState(void);
void btlAddEncounterExclusionId(BtlMainState *state, s32 id);

} /* extern "C" */

extern "C" {
void FUN_00394b0c(void);
}

#ifdef __cplusplus
extern "C" {
#endif

void btlMarkSurvivalSkillsUsed(u32 id);

#ifdef __cplusplus
}
#endif

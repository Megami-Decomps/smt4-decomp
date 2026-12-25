#include "battle/BtlMainAccess.h"
#include "battle/BtlEntryA.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlBuildSummary.h"

extern "C" {

/* The share of an action's HP damage that its user gets back. */
f32 btlEntryGetHpDrainRate(u32 listedId)
{
    BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), listedId);
    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, btlGetMainState(), entry);
    return (f32)summary.base.hpDrainPercent * 0.01f;
}

} /* extern "C" */

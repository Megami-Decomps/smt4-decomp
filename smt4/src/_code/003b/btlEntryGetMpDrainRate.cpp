#include "battle/BtlEntry.h"
#include "battle/btlMain.h"
#include "battle/BattleEntrySummary.h"
#include "battle/BtlMainAccess.h"
#include "battle/BtlGlobals.h"

extern "C" {
void btlEntryBuildSummary(BattleEntrySummary* summary, BtlMainState* state, const BtlEntry* entry);

// The share of an action's damage that its user gets back.
f32 btlEntryGetMpDrainRate(u32 listedId)
{
    BtlEntry* entry = btlMainFindEntryByListedId(btlGetMainState(), listedId);
    BattleEntrySummary summary;
    btlEntryBuildSummary(&summary, btlGetMainState(), entry);
    return (f32)summary.mpDrainPercent * 0.01f;
}
}

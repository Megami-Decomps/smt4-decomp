#include "battle/BtlEntry.h"
#include "battle/btlMain.h"

#include "battle/BattleEntrySummary.h"
#include "battle/BtlMainAccess.h"
#include "battle/BtlGlobals.h"

extern "C" {
void btlEntryBuildSummary(BattleEntrySummary* result, BtlMainState* state, const BtlEntry* entry);

// The share of an action's damage that its user gets back.
f32 btlEntryGetHpDrainRate(u32 id)
{
    BtlEntry* entry = btlMainFindEntryByListedId(btlGetMainState(), id);
    BattleEntrySummary summary;
    btlEntryBuildSummary(&summary, btlGetMainState(), entry);
    return static_cast<f32>(static_cast<u32>(summary.hpDrainPercent)) * 0.01f;
}
}

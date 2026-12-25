#ifndef BATTLE_BTLBUILDSUMMARY_H
#define BATTLE_BTLBUILDSUMMARY_H

#include "battle/btlMain.h"
#include "battle/BtlEntry.h"
#include "battle/BattleEntrySummary.h"

extern "C" {
/* Describes the action `entry` is about to take. */
void btlEntryBuildSummary(BattleEntrySummary *summary, BtlMainState *battle, const BtlEntry *entry);
}

#endif

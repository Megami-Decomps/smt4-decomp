#ifndef BATTLE_BTLBUILDSUMMARY_H
#define BATTLE_BTLBUILDSUMMARY_H

#include "battle/btlMain.h"
#include "battle/BtlEntryA.h"
#include "battle/BattleEntrySummary.h"

extern "C" {
/* Describes the action `entry` is about to take. */
void btlEntryBuildSummary(BattleEntrySummaryA *summary, BtlMainStateA *battle, BtlCombatantEntryA *entry);
}

#endif

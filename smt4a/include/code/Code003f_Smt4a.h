#pragma once
#include "common.h"

/* Functions in the 0x003f0000 code block whose subsystem is not known yet; each declaration matches its definition. */
struct BtlMainStateA;
struct Pair40;
struct IdRecord;
struct RecordOwner;
extern "C" {

/* The statuses the combatant gains (`gains`) or else loses when the turn ends: marks the smirk. */
void btlTargetMarkSmirk(BtlMainStateA *battle, s32 listedId, s32 gains);

s32 pairedEntryTableContains(BtlMainStateA *table, s32 value);

void pair40Set(Pair40 *obj, u32 a, u32 b);

IdRecord * FUN_003f01d0(RecordOwner *owner, u32 id);

} /* extern "C" */

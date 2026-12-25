/* Choosing an action's target by a rule (battle/BtlTargetRule.h). */
#ifndef SMT4A_BATTLE_BTLSELECTTARGET_H
#define SMT4A_BATTLE_BTLSELECTTARGET_H

#include "common.h"
#include "battle/BtlTargetRule.h"
#include "battle/btlScript.h"

struct BtlMainStateA;

extern "C" void btlSelectTargetByRule(BtlMainStateA **owner, u32 rule, u32 argument, s32 remember);

/* What every scrComm_Battle_Target* command does: applies `rule` to the unit the AI script runs for. */
static __inline void scrSelectTarget(BtlTargetRule rule, u32 argument)
{
    btlSelectTargetByRule(reinterpret_cast<BtlMainStateA **>(g_btlScriptUnit), rule, argument, 1);
}

#endif

/* Choosing an action's target by a rule (battle/BtlTargetRule.h). */
#ifndef SMT4_BATTLE_BTLSELECTTARGET_H
#define SMT4_BATTLE_BTLSELECTTARGET_H

#include "common.h"
#include "battle/BtlTargetRule.h"
#include "battle/btlScript.h"

struct BtlMainState;

extern "C" void btlSelectTargetByRule(BtlMainState **owner, u32 rule, u32 argument);

/* What every scrComm_Battle_Target* command does: applies `rule` to the unit the AI script runs for. */
static __inline void scrSelectTarget(BtlTargetRule rule, u32 argument)
{
    btlSelectTargetByRule(reinterpret_cast<BtlMainState **>(g_btlScriptUnit), rule, argument);
}

#endif

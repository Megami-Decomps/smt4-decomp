#include "battle/BtlMainAccess.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"
#include "battle/BattleSkillResponseMasks.h"

extern "C" {
/* Skill 0x105 for a combatant whose flags let it answer any normal attack, otherwise 0. */
u32 btlGetAttackAnswerSkill(u32 id)
{
    BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), id);
    u32 result = 0;
    if ((entry->flags & g_btlSkillResponseMasks.actionBlocked) != 0)
        result = 0x105;
    return result;
}
}

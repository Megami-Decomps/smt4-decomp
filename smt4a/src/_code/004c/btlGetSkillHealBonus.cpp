#include "battle/BtlMainAccess.h"
#include "gamedata/NkmBaseRecordA.h"
#include "battle/BtlSkillModifiers.h"
#include "battle/btlMain.h"
#include "battle/BattleSkillResponseMasks.h"
#include "gamedata/SkillDataRecord.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"

extern "C" {
u32 playerGetSkillRank(u32 id); // declcheck: local (the shared declaration does not compile here or changes this unit)
s32 skillSumRankBonuses(SkillDataRecordA *skill, u32 value, s32 mode);
s32 skillSumAffinityBonuses(SkillDataRecordA *skill, s32 value, s32 mode);
s32 demonGetSkillAffinity(u32 source, u32 skillId); // declcheck: local (the shared declaration does not compile here or changes this unit)

s32 btlGetSkillHealBonus(u32 unitId, u32 skillId)
{
    BtlCombatantEntryA *unit = btlMainFindEntryByListedId(btlGetMainState(), unitId);
    if (g_btlSkillResponseMasks.mappedKind & unit->flags) {
        SkillDataRecordA *skill = skillDataFindById(skillId);
        if (skill) {
            return skillSumRankBonuses(skill, playerGetSkillRank(skillId), 2);
        }
    } else if (unit->flags & g_btlSkillResponseMasks.sourceKind) {
        SkillDataRecordA *skill = skillDataFindById(skillId);
        if (skill) {
            return skillSumAffinityBonuses(skill, demonGetSkillAffinity(unit->data.sourceId, skillId), 2);
        }
    } else if (unit->flags & g_btlSkillResponseMasks.demonKind) {
        SkillDataRecordA *skill = skillDataFindById(skillId);
        if (skill) {
            struct SignedIdView { u8 unk00[0x166]; s16 id; };
            return skillSumAffinityBonuses(skill, demonCategoryModifier(reinterpret_cast<const SignedIdView *>(unit)->id, skill), 2);
        }
    }
    return 0;
}
}

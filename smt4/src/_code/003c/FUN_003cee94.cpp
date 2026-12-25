/* NON_MATCHING: 28 lines. With the callees' shared swap argument held in one local (retail keeps the zero in r9 for
 * all three calls), retail sets that zero before loading the command's kind and skill, and places the 0x2A/0x10 result
 * tail before the item path's FUN_003daf3c tail. */
#include "battle/ActionKindSelection.h"
#include "shard/W4_W4Match2_BtlUnits.h"
#include "gamedata/SkillDataLookup.h"
#include "gamedata/ConsumableRecord.h"

struct BtlMainState;
struct BattleResourceOwner;
struct BattleActionDescription {
    u32 id;
    u8 unk04[0x10];
    u32 category;
    u8 unk18[0xA];
};
struct BattleResourceLookupView { u8 unk00[0x28]; u32 attributes; };
extern "C" {
extern BattleResourceOwner *g_btlAux; // declcheck: local (kept as drafted until this unit is rewritten)
BattleActionDescription btlEntryBuildSummary(BtlMainState *, BtlEntry *);
void aocEntryBlockStore(BattleResourceOwner *, u32, u32, s32, u32);
void objectSetResultFromLookup(BattleResourceOwner *, u32, u32, u32);
void FUN_003daf3c(BattleResourceOwner *, s32, u32, s32);

void FUN_003cee94(BtlMainState **battle, ActionKindSelection *selection)
{
    s16 kind = selection->command->kind;
    s32 resourceId = selection->command->skill;
    u32 enabled = 1;
    bool normal = true;
    /* the callees' invert/swap argument: never swaps the variant here */
    s32 swapVariants = 0;
    if (kind == 1) {
        if (reinterpret_cast<BtlEntry *>(selection->entry)->flags & 0x2A)
            enabled = 0;
        u16 id = btlEntryBuildSummary(*battle, reinterpret_cast<BtlEntry *>(selection->entry)).id;
        u8 category = btlEntryBuildSummary(*battle, reinterpret_cast<BtlEntry *>(selection->entry)).category;
        aocEntryBlockStore(g_btlAux, category, enabled, swapVariants, id);
        return;
    }
    if (kind != 2 && kind != 3) {
        if (kind != 8)
            return;
        u16 itemResource = itemTableGetItemRecord(resourceId)->skillId;
        if (!itemResource) {
            if (reinterpret_cast<BtlEntry *>(selection->entry)->flags & 0x10)
                enabled = 0;
            FUN_003daf3c(g_btlAux, resourceId, enabled, swapVariants);
            return;
        }
        resourceId = itemResource;
    }
    u32 category = (reinterpret_cast<BattleResourceLookupView *>(skillDataFindById(resourceId))->attributes >> 5) & 0xF;
    if (category == 2 || category == 3 || category == 4)
        normal = false;
    if (reinterpret_cast<BtlEntry *>(selection->entry)->flags & 0x2A)
        enabled = !normal;
    else if (reinterpret_cast<BtlEntry *>(selection->entry)->flags & 0x10)
        enabled = normal;
    objectSetResultFromLookup(g_btlAux, resourceId, enabled, swapVariants);
}
}

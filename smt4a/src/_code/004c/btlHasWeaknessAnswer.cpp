#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "gamedata/SourceMetadata.h"
#include "gamedata/SkillDataRecord.h"
#include "battle/BtlGlobals.h"

extern "C" {
void source4CCopyHalves(const BtlCombatantEntryA *entry, u16 *values);

/* Whether one of the combatant's skills answers a hit on its weakness. */
u32 btlHasWeaknessAnswer(u32 id)
{
    BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), id);
    u16 values[10] = {0};
    source4CCopyHalves(entry, values);
    for (s32 i = 0; i < 9; ++i) {
        if (values[i] != 0) {
            SourceMetadataFlags *metadata = reinterpret_cast<SourceMetadataFlags *>(dataTable41FindById(values[i]));
            if (metadata != NULL && (metadata->flags & 2) != 0) {
                return (metadata->flags & 2) >> 1;
            }
        }
    }
    return 0;
}
}

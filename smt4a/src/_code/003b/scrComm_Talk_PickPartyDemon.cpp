#include "battle/BtlMainAccess.h"
#include "util/Random.h"
#include "battle/btlMain.h"
#include "battle/BattleMessageMasks.h"
#include "shard/W5_W5Match5_GameSaveViews.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "gamedata/SaveSlotTable.h"
#include "util/BitsAndBytes_VariantF_Shard004B.h"

struct TalkCandidateParty {
    u8 unk0000[0x1c88];
    s8 slots[24];
    s8 activeSlots[3];
    u8 count;
};
extern "C" {
extern BattleMessageFlagMasks g_btlMessageFlagMasks;
s32 scrGetArg(u32);
void scrSetResult(s32);
u32 slotIsReservePick(SlotRecordA *);

enum { LISTED_COUNT = 109 };

/* Script command: a random demon of the player's, not `argument 0`, that is able to act: from the stock, as its slot
 * after the listed ids; when only the ones in the battle are left, the listed id of one of those; -1 for none. */
u32 scrComm_Talk_PickPartyDemon()
{
    u32 excludedId = scrGetArg(0);
    s8 candidates[24] = {0};
    s32 result = -1;
    s8 available = 0;
    s8 active = 0;
    s32 index = 0;
    s32 count = ((TalkCandidateParty *)gameGetSlotTable())->count;
    if (count > 0) {
        do {
            s8 slot = ((TalkCandidateParty *)gameGetSlotTable())->slots[index];
            if (slot >= 0) {
                SlotRecordA *record = gameGetSlotRecord(slot);
                if (!bitsAt60Test(record, 1) &&
                    !bitsAt60Test(record, 10) && record->id != excludedId) {
                    if (!slotIsReservePick(record)) {
                        candidates[available] = slot;
                        ++available;
                    } else {
                        ++active;
                    }
                }
            }
            ++index;
        } while (index < ((TalkCandidateParty *)gameGetSlotTable())->count);
        if (available > 0) {
            s8 pick = (s8)randRange((u16)(available - 1));
            result = candidates[pick] + LISTED_COUNT;
        } else if (active > 0) {
            s8 selected = (s8)randRange((u16)(active - 1));
            s8 seen = 0;
            for (s32 entryIndex = 0; entryIndex < LISTED_COUNT; ++entryIndex) {
                BtlCombatantEntryA *entry = &btlGetMainState()->entries[entryIndex];
                if ((g_btlMessageFlagMasks.entryPresent & entry->flags) && !(entry->flags & g_btlMessageFlagMasks.entryDown) &&
                    entry->ids[0] >= 0 && (entry->flags & g_btlMessageFlagMasks.entryDemon)) {
                    if (selected == seen) {
                        result = entry->ids[0];
                        break;
                    }
                    ++seen;
                }
            }
        }
    }
    scrSetResult(result);
    return 1;
}
}

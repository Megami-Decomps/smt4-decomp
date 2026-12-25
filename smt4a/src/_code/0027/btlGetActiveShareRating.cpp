#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"
#include "battle/BtlGlobals.h"

extern "C" {

/* Rates the share of live, flagged roster records against the battle's total: 5 when there is no
 * battle or group or the share is at least 70%, 4 from 40%, else 3. */
u32 btlGetActiveShareRating(void)
{
    if (btlGetMainState() == NULL) {
        return 5;
    }
    s16 group = btlGetMainState()->talkResult.enemyId;
    if (reinterpret_cast<void *>(btlFindEntryBlockByMemberId(btlGetMainState(), group)) == NULL) {
        return 5;
    }
    s32 percent = 0;
    s16 total = btlGetMainState()->unk1EC0;
    s32 count = 0;

    for (s32 i = 0; i < 109; i++) {
        BattleRosterRecordA *record = &btlGetMainState()->roster[i];
        if ((record->liveFlags.unk50 & 1) && (record->liveFlags.unk50 & 2) && (record->liveFlags.unk50 & 0x10) &&
            !(record->liveFlags.unk10C & 2)) {
            count++;
        }
    }
    if (total != 0) {
        percent = count * 100 / total;
    }
    if (percent >= 70) {
        return 5;
    }
    return (percent <= 39) ? 3 : 4;
}

} /* extern "C" */

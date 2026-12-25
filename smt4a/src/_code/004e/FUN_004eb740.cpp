/* NON_MATCHING: 24 lines. Retail passes the command's float payload from s16, which the function never sets (the
 * original read an uninitialised float local); with the payload left unset and the command passed by value
 * (btlAppendPendingCommand's real signature) the function is IDENTICAL, but that is undefined behaviour, so the
 * payload is 0.0f here. */
#include "battle/btlMain.h"
#include "battle/btlAction.h"
#include "battle/BattleUnit.h"
#include "battle/BattleCommandValue.h"
#include "battle/BtlPendingCommandsA.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"
#include "Model/MoriModelManager.h"
#include "battle/BtlGlobals.h"

struct BattleEventOwnerRef;
struct BattleEventCandidate;
struct BattleCommandSaveView {
    u8 unk00000[0x27e3e];
    u8 pending; // 0x27e3e
};

// This view includes the four-byte prefix before btlUnitGet's payload pointer.
struct BattleCommandSlot {
    void setCommand(u8 value) { command = value; }
    u32 flags;
    u8 unk04[5];
    u8 command;
    u8 unk0a[0x1254 - 0xa];
};
typedef char BattleCommandSlotSizeCheck[sizeof(BattleCommandSlot) == 0x1254 ? 1 : -1];

extern "C" {
u32 FUN_004ea0c0(BattleEventOwnerRef *owner, const BattleEventCandidate *candidate);
s32 battleTryRecruitEnemy(BtlMainStateA *state);
BtlCombatantEntryA *btlFindFirstEnemy(BtlMainStateA *state);

// Finish this action slot, queuing the recovery command when the event permits it.
void FUN_004eb740(BtlMainStateA **reference, const BattleEventCandidate *candidate)
{
    if ((*reference)->commandFilter.mode == 8) {
        reinterpret_cast<BattleCommandSlot *>(g_btlAction.slots)[(*reference)->unitRecord.currentSlot].setCommand(0x26);
        return;
    }
    if (FUN_004ea0c0(reinterpret_cast<BattleEventOwnerRef *>(reference), candidate)) {
        reinterpret_cast<BattleCommandSlot *>(g_btlAction.slots)[(*reference)->unitRecord.currentSlot].setCommand(0x24);
        return;
    }
    if (battleTryRecruitEnemy(*reference)) {
        BtlCombatantEntryA *entry = btlFindFirstEnemy(*reference);
        BtlMainStateA *state = *reference;
        BattleCommandValue payload;
        payload.real = 0.0f;
        BtlPendingCommand command;
        command.kind = 1;
        command.unitIndex = state->roster->combatant.combatantIndex;
        command.first = entry->selectionIndex;
        command.second = payload.word;
        btlAppendPendingCommand(state, command);
        reinterpret_cast<BattleCommandSaveView *>(gameDataBlocksGetSaveData())->pending = 0;
    }
    reinterpret_cast<BattleCommandSlot *>(g_btlAction.slots)[(*reference)->unitRecord.currentSlot].setCommand(0x26);
}
}

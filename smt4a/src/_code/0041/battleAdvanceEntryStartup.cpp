#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "battle/btlUI.h"
#include <stddef.h>
#include "battle/BtlUiGlobal.h"

namespace {
struct EntryStartupStep {
    u8 unk00[8];
    u32 state;
    u32 frames;
    s32 phase;
};
struct StageHeightRecord { u8 unk00[0x18]; f32 height; };
typedef char EntryStartupStepOffsets[offsetof(EntryStartupStep, state) == 8 &&
    offsetof(EntryStartupStep, phase) == 0x10 && sizeof(StageHeightRecord) == 0x1C ? 1 : -1];
}
extern "C" {
extern BtlAuxA *g_btlAux; // declcheck: local (the shared declaration does not compile here or changes this unit)
extern StageHeightRecord DAT_00529780[];
s32 pairedAvailabilityGetState(u32 slot);
s32 screenFaderIsSettled(u32 slot);
s32 btlStageGetModeIndex(u32 context);
void FUN_004f5238(BtlAuxA *context, u32 first, u32 second, u32 kind,
                  u32 enabled, u32 mode, u32 flags, u32 active, u32 extra, f32 x, f32 y);
void btlUiEnterStateEntryStartup(BtlUiA *ui);
s32 dialogIsActive(void);
void dialogClose(s32 mode);
s32 btlUiIsIdleB(BtlUiA *ui);
void slotSetRequest(s32 slot, s32 mode, s32 value);
void btlStageResetAndClearCameraFlag(BtlAuxA *context);
void partyModelSlotsLoad(BtlMainStateA *battle);
s32 btlStartEntries(BtlMainStateA *battle);

// Close the battle overlay, request the next slot, then load and start the party entries.
void battleAdvanceEntryStartup(EntryStartupStep *step)
{
    if (step->phase == 0) {
        if (pairedAvailabilityGetState(0) == 3) {
            f32 height = 0.0f;
            s32 index = btlStageGetModeIndex(reinterpret_cast<u32>(step));
            if (index >= 0)
                height = DAT_00529780[index].height;
            FUN_004f5238(g_btlAux, 0, 0, 9, 0, 6, 0, 1, 0, 0.0f, height);
            btlUiEnterStateEntryStartup(g_btlUiBlock);
            if (dialogIsActive())
                dialogClose(1);
            ++step->phase;
        }
    } else if (step->phase == 1) {
        if (btlUiIsIdleB(g_btlUiBlock) && (!dialogIsActive() || step->frames >= 55)) {
            slotSetRequest(0, 10, 255);
            ++step->phase;
        }
    } else if (step->phase == 2) {
        if (screenFaderIsSettled(0)) {
            btlStageResetAndClearCameraFlag(g_btlAux);
            partyModelSlotsLoad(btlGetMainState());
            ++step->phase;
        }
    } else if (step->phase == 3) {
        if (btlStartEntries(btlGetMainState()))
            step->state = 3;
    }
}
}

#include "battle/btlMain.h"
#include "shard/W6_W6Match1_BattleVersionResources.h"

struct AuxiliaryResourceView {
    /* 0x0000 */ u8 unk0000[0x2e20];
    /* 0x2e20 */ BattleVersionResourceSlot slots[4];
};

extern "C" void __aeabi_memcpy4(void* destination, const void* source, u32 size);

extern "C" u32 btlEffectTransitionFilesReady(BtlAuxA* auxiliary)
{
    AuxiliaryResourceView* resources = (AuxiliaryResourceView*)auxiliary;
    for (s32 index = 0; index < 4; ++index) {
        BattleVersionResourceSlot snapshot;
        __aeabi_memcpy4(&snapshot, &resources->slots[index], sizeof(snapshot));
        if ((snapshot.readiness.flags & 1) && snapshot.data == NULL) {
            return 0;
        }
    }
    return 1;
}

#include "battle/btlEffect.h"

extern "C" {

s32 libc_strncmp(BtlEffectSlot *slot, u32 a, u32 b);
u32 libc_strlen(u32 value);

extern BtlEffectGlobals g_btlEffect;

/* The id the effect's PANEL timing entry gives for the status panel's change, or -1. */
u32 btlEffectGetPanelId(BtlEffectOwnerA *owner)
{
    BtlEffectSlot *slot;
    u32 value;
    s32 offset;
    s32 i;

    if (owner->slots != NULL) {
        for (i = 0; i < BTL_EFFECT_SLOTS; i++) {
            offset = i * sizeof(BtlEffectSlot) + offsetof(BtlEffectSlotBlock, entries);
            slot = (BtlEffectSlot *)((u8 *)owner->slots + offset);
            if (slot != NULL) {
                value = libc_strlen(g_btlEffect.unk0C);
                if (libc_strncmp(slot, g_btlEffect.unk0C, value) == 0) {
                    return slot->id;
                }
            }
        }
    }
    return 0xFFFFFFFF;
}

} /* extern "C" */

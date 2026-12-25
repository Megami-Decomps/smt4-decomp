#include "shard/Shard0033.h"
#include "shard/PassiveSkill.h"
#include "gamedata/SkillDataRecord.h"
#include "code/Code0022_Smt4a.h"
#include "gamedata/SaveSlotRecord.h"

extern "C" {
extern MenuState *g_menuState;
void sysMemClear(void *destination, u32 size);
void __aeabi_memcpy(void *destination, const void *source, u32 size);
s32 playerGetSkillRank(s32 id); // declcheck: local (the shared declaration does not compile here or changes this unit)
s32 partyFindSlotById(u32 id);
s32 demonGetSkillAffinity(void *unit, s32 skillId); // declcheck: local (the shared declaration does not compile here or changes this unit)
s32 btlDemonSkillCategoryModifier(s16 id, const SkillDataRecordA *skill);

// Set the short menu message and refresh its skill-use count for the current unit.
void btlMenuSetMessageText(const char *text)
{
    // The menu's message/count tail extends beyond the shared MenuState prefix.
    struct MessageTail {
        u8 unk000[0x6c];
        char text[61];
        u8 unk0A9[3];
        s32 unitId;
        u8 usePartySlot;
        u8 unk0B1[3];
        s32 count;
        s8 hideCount;
    };
    struct MessageView {
        u8 unk000[0x10];
        u8 hasText;
        u8 useMappedCount;
        u8 unk012[2];
        s32 mode;
        s16 skillId;
        u8 unk01A[0x1e6];
        MessageTail tail;
    };
    typedef char MessageTailSizeCheck[sizeof(MessageTail) == 0xbc ? 1 : -1];
    typedef char MessageViewSizeCheck[sizeof(MessageView) == 0x2bc ? 1 : -1];
    MessageView *menu = reinterpret_cast<MessageView *>(g_menuState);
    menu->hasText = 0;
    if (text != NULL) {
        sysMemClear(menu->tail.text, sizeof(menu->tail.text));
        for (s32 length = 0; length < 61; ++length) {
            if (text[length] == '\0') {
                __aeabi_memcpy(menu->tail.text, text, length + 1);
                menu->hasText = 1;
                break;
            }
        }
        menu = reinterpret_cast<MessageView *>(g_menuState);
        menu->tail.count = 0;
        if (menu->mode == 2) {
            MessageTail *tail = &menu->tail;
            if (menu->tail.hideCount == 1)
                return;
            s32 count;
            if (menu->useMappedCount != 0) {
                count = playerGetSkillRank(menu->skillId) - 1;
                menu->tail.count = count;
                count = count > 0 ? count : 0;
            } else {
                if (menu->tail.unitId <= 0) {
                    return;
                }
                if (tail->usePartySlot != 0) {
                    s32 slot = partyFindSlotById(static_cast<u16>(menu->tail.unitId));
                    if (slot < 0) {
                        return;
                    }
                    SlotRecordA *unit = gameGetSlotRecord(slot);
                    count = demonGetSkillAffinity(unit, menu->skillId);
                } else {
                    const SkillDataRecordA *skill = skillDataFindById(menu->skillId);
                    count = btlDemonSkillCategoryModifier(static_cast<s16>(menu->tail.unitId), skill);
                }
            }
            menu->tail.count = count;
        }
    }
}
}

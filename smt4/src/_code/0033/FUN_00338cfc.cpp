/* NON_MATCHING: retail keeps a zero term in r7 that it adds to the base chance (and saves r7/r8), adds the result of
 * a linker-inlined `mov r0, #0` call after the 70 clamp, tests bit 5 of the word at 0x44ac as part of a 64-bit
 * mask (and/movs) and shares the flag-8 store with the fail tail; the member status tests and operand orders match. */
#include "common.h"
#include "util/Random.h"
#include "gamedata/NkmBaseRecord.h"
#include "battle/BattleBalanceRow.h"
#include "gamedata/NkmEnemyLookup.h"
#include "gamedata/GamePlayerData.h"

// Battle main state: only the fields the escape roll uses.
struct BattleMain {
    u8 unk0000[0xc8];
    u32 enemyIds[6];        // 0xc8: id word, low halfword is the demon id
    u32 rules;              // 0xe0: bit 16 = escape always fails, bit 17 = escape disabled
    u8 unk00e4[0x14c - 0xe4];
    u8 escapeRule;          // 0x14c: 1 = needs a race 0x27 ally, 2 = always fails, 3 = always succeeds
    u8 unk14d[0x44a0 - 0x14d];
    u32 flags;              // 0x44a0: bit 1/2 = escape failed, bit 3 = no eligible ally
    u8 unk44a4[4];
    u32 flags2;             // 0x44a8
    u32 flags3;             // 0x44ac
};

struct PartyMember {
    u8 unk00[0x18];
    s16 power0;             // 0x18
    s16 power1;             // 0x1a
    u8 unk1c[0x44 - 0x1c];
    u16 status;             // 0x44
};

struct SlotTable {
    u8 unk0000[0x9108];
    s8 partyActive[3];      // 0x9108
};

extern "C" {

PartyMember* saveResolvePartySlot(s32 index);
s32 FUN_002973ec(void);
SlotTable* gameGetSlotTable(void);

// Rolls the escape attempt: sets bits 1-2 of the battle flags when the escape fails.
void FUN_00338cfc(BattleMain* battle, s32 sureEscape)
{
    u32 flags = battle->flags;
    battle->flags = flags & ~6u;
    if ((battle->flags3 & 0x20) != 0) return;
    if ((battle->flags2 & 0x4000) != 0) return;
    if ((battle->flags2 & 0x8000) != 0) {
        battle->flags |= 6;
        return;
    }
    if ((flags & 0x200) != 0) return;
    if ((battle->rules & 0x10000) != 0) {
        battle->flags |= 6;
        return;
    }
    if ((battle->rules & 0x20000) != 0) return;

    if (sureEscape != 0) {
        if (randRange(99) < 0x46) return;
    } else {
        if (battle->escapeRule == 1) {
            s32 i = 0;
            for (; i < 6; i++) {
                u32 id = battle->enemyIds[i];
                if (id != 0) {
                    NkmBaseRecord *devil = nkmBaseGetRecord(id & 0xffff);
                    if (devil != NULL && devil->race == 0x27) break;
                }
            }
            if (i >= 6) {
                battle->flags |= 8;
                return;
            }
        } else if (battle->escapeRule == 2) {
            battle->flags |= 6;
            return;
        } else if (battle->escapeRule == 3) {
            return;
        }

        f32 allyPower = 0.0f;
        f32 enemyPower = 0.0f;
        if ((gameGetPlayerData()->ailments & 2) == 0) {
            allyPower = (f32)(gameGetPlayerData()->stats[3] + gameGetPlayerData()->stats[4]);
        }
        for (s32 i = 0; i < 3; i++) {
            if (gameGetSlotTable()->partyActive[i] >= 0) {
                PartyMember* member = saveResolvePartySlot(i);
                if ((member->status & 2) == 0) {
                    if ((member->status & 0x400) == 0) {
                        if ((member->status & 4) == 0) {
                            s32 power = member->power0 + member->power1;
                            if ((f32)power > allyPower) allyPower = (f32)power;
                        }
                    }
                }
            }
        }
        for (s32 i = 0; i < 6; i++) {
            u32 id = battle->enemyIds[i];
            if (id != 0) {
                NkmEnemyRecord* record = nkmEnemyFindById(id & 0xffff);
                if (record != NULL) {
                    u32 power = record->stats[3] + record->stats[4];
                    if ((f32)power > enemyPower) enemyPower = (f32)power;
                }
            }
        }
        s32 chance = (s32)((allyPower - enemyPower) * 0.2f) + 0x2d;
        chance = (s32)(btlGetBalanceRow()->escapeRate * (f32)chance);
        if (FUN_002973ec() != 0) {
            if (FUN_002973ec() == 1) chance = 0x50;
        } else if (chance < 0x1e) {
            chance = 0x1e;
        } else if (chance >= 0x47) {
            chance = 0x46;
        }
        if (randRange(100) <= chance) return;
    }
    battle->flags |= 6;
}

} /* extern "C" */

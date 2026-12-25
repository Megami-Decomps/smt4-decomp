/* NON_MATCHING: retail loads the three palette bytes before the depth multiplies; this build interleaves them. Three
 * single-use snapshots of the bytes match, but only steer the scheduling (as in the twin Obj4209d8::getCellColor). */
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "shard/W6_W6Match7_BattleEffects.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"
#include "battle/BtlGlobals.h"

/* unit-local: the current and maximum value of a stat, copied out together. */
struct HealthPair {
    s32 current;
    s32 maximum;
};

struct BattleTintOwner {
    u32 unk00;
    BtlMainStateA *battle;
};

extern "C" {
extern BattleEffectGlobals g_battleEffectSettings;
s32 mathTriangleWaveBlend(s32 first, s32 second, s32 period, s32 time, s32 invert);

/* Computes the pulsing low-health or status tint for the combatant in this cell. */
u32 battleEffectGetTint(BattleTintOwner *owner, s32 index)
{
    BattleEffectSetup *effect = &owner->battle->roster[index].render;
    BtlCombatantEntryA *combatant = btlMainFindEntryByListedId(owner->battle, effect->group);
    if (effect->flags & 8) {
        HealthPair health = *(const HealthPair *)&combatant->data.hp;
        if (health.current * 100 / health.maximum < 20) {
            return (u32)mathTriangleWaveBlend(0, 255, 30, owner->battle->drawCounters.markerTimer, 0) << 24;
        }
        u32 intensity = mathTriangleWaveBlend(0, 128, 30, owner->battle->drawCounters.markerTimer, 0);
        return (intensity << 24) | (intensity << 16) | (intensity << 8);
    }
    if (combatant != NULL && (g_battleEffectSettings.flashMask & combatant->flags) != 0 && (combatant->data.statusFlags & 0x10) != 0) {
        const f32 depth = g_battleEffectSettings.scale;
        u8 scaledRed = (u8)((f32)g_battleEffectSettings.red * depth);
        u8 scaledGreen = (u8)((f32)g_battleEffectSettings.green * depth);
        u8 scaledBlue = (u8)((f32)g_battleEffectSettings.blue * depth);
        u8 red = mathTriangleWaveBlend(scaledRed, g_battleEffectSettings.red, g_battleEffectSettings.pulsePeriod, effect->pulseTime, 0);
        u8 green = mathTriangleWaveBlend(scaledGreen, g_battleEffectSettings.green, g_battleEffectSettings.pulsePeriod, effect->pulseTime, 0);
        u8 blue = mathTriangleWaveBlend(scaledBlue, g_battleEffectSettings.blue, g_battleEffectSettings.pulsePeriod, effect->pulseTime, 0);
        u32 rgb = ((u32)red << 24) | ((u32)green << 16) | ((u32)blue << 8);
        return rgb | g_battleEffectSettings.alpha;
    }
    return 0;
}
} /* extern "C" */

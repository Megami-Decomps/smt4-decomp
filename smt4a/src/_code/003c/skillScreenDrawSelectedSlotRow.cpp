#include <stdio.h>
#include "camp/Unite/UniteWork.h"
#include "camp/Unite/UniteDraw.h"
#include "shard/TextureDrawCall.h"
#include "AsdSDK/Source/Gfx/Text/AsdText.h"
#include "text/TextDraw.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"
#include "code/Code002a_VariantA.h"
#include "code/Code004b_Smt4a.h"
#include "gamedata/nkm/NkmGrowEvent.h"
#include "shard/W5_W5Match2_PairedIds.h"
#include "shard/W6_W6Match8_BattleDebug.h"
#include "gamedata/GameDataAccess.h"
#include "ui/NumberFont.h"

extern "C" {
void FUN_00185e84(s16 id, s32 x, s32 y, u32 layer, u32 a, u32 b);
void statDrawClampedDelta(SlotRecordA *record, s16 id, s32 x, s32 y, u32 layer, u32 a);

/* Draws the highlighted row of the skill screen's slot list: the button strip and, for a filled slot,
 * the frame, the skill's name, its icon and its cost; an empty slot gets the placeholder dashes. */
void skillScreenDrawSelectedSlotRow(UniteWorkA *work, SlotRecordA *record, s32 x, s32 y, f32 effect)
{
    char text[64];
    s32 row;
    const TextureTableEntryIV *frame;
    s32 button;
    u32 color;
    s32 mode;
    const TextureTableEntryIV *part;

    row = listCursorGetRowIfUnblocked(&work->inheritanceA.slotList);
    frame = asdTMTexTableEntryAt(0x1a, row + 0x23c);
    button = listCursorGetRowIfUnblocked(&work->inheritanceA.slotList) + 0x20;
    largeGridDrawButtonStrip(work, frame->x + x, frame->y + y, effect, button);
    if (work->inheritanceA.slots[row] == 0) {
        color = SKILL_NAME_COLOR;
        mode = recordGetModeForId(work->buttonsA.regions[button]);
        if (mode == 1 || mode == 2 || mode == 6) {
            color = SKILL_NAME_COLOR_PRESSED;
        }
        sprintf(text, "\x81\x7c \x81\x7c \x81\x7c");
        part = asdTMTexTableEntryAt(0x1a, 0x1a2);
        textDrawString(frame->x + part->x + x, frame->y + part->y + y, 0.0f, 3, 0.0f, color, effect, text);
        return;
    }
    texDrawTableEntryAtStoredOrigin(2, 0x1a, 0x19f, frame->x + x, frame->y + y, 0x83);
    texDrawTableEntryAtStoredOrigin(2, 0x1a, 0x1a0, frame->x + x, frame->y + y, 0x83);
    color = SKILL_NAME_COLOR;
    mode = recordGetModeForId(work->buttonsA.regions[button]);
    if (mode == 1 || mode == 2 || mode == 6) {
        color = SKILL_NAME_COLOR_PRESSED;
    }
    sprintf(text, "%s", aocIndexValueOrDefault(work->inheritanceA.slots[row]));
    part = asdTMTexTableEntryAt(0x1a, 0x1a2);
    textDrawString(frame->x + part->x + x, frame->y + part->y + y, 0.0f, 2, 0.0f, color, effect, text);
    part = asdTMTexTableEntryAt(0x1a, 0x1a1);
    FUN_00185e84(work->inheritanceA.slots[row], frame->x + part->x + x, frame->y + part->y + y, 0x74, 0, 0);
    if (!recordContainsPairedId((const PairedIdList *)record, work->inheritanceA.slots[row])) {
        partyRecordSetEquippedItemClampRank(record, work->inheritanceA.slots[row], row);
    }
    statDrawClampedDelta(record, work->inheritanceA.slots[row], frame->x + part->x + x, frame->y + part->y + y, 0x74, 0);
    part = asdTMTexTableEntryAt(0x1a, 0x1a6);
    numberFontDrawFormatted(1, frame->x + part->x + x, frame->y + part->y + y, 1, 4, 0x79, "%d", skillGetAdjustedCost(record, work->inheritanceA.slots[row]));
}

} /* extern "C" */

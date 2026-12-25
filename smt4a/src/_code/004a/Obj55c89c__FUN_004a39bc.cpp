/* NON_MATCHING: the two choice constants are loaded in reverse order, and the price is negated before setting panelSetMode3's second argument instead of after. */
#include "shard/Shard004A.h"
#include "classes/Obj55c89c.h"
#include "shop/ShopItemDescription.h"

// A local aligned view avoids adding u16 list entries to Screen4A's odd-address opaque byte region.
struct BibleSummonConfirmationView {
    u8 unk000[0x94];
    s8 rank;
    u8 unk095[0x7CC];
    u8 mode;
    u8 unk862[2];
    BibleAnalyzeListEntry entries[1];
};
typedef char BibleSummonConfirmationOffsets[
    offsetof(BibleSummonConfirmationView, rank) == 0x94 &&
    offsetof(BibleSummonConfirmationView, mode) == 0x861 &&
    offsetof(BibleSummonConfirmationView, entries) == 0x864 ? 1 : -1];

extern "C" {
s32 scrRunOpcodesStub(u32 script);
u32 compendiumComputeSummonCost(u16 id, u8 mode, u32 option, u32 highRank, u32 flags);
void panelSetMode3(u32 value, s32 option);
void objBInitBlocks274300(void);
void messageMainSetTargetFlags(u32 flags);
void flagValueSub(u32 id, s32 value);
void buttonHelpSetPreset(u32 preset);

// Resolve the dynamically arranged summon/cancel/alternate choices after the message script completes.
}

void Obj55c89c::FUN_004a39bc()
{
    Screen4A * screen = reinterpret_cast<Screen4A *>(this);
    if (scrRunOpcodesStub(screen->job) != 2)
        return;
    s32 choices[4];
    if (FUN_00370794() == 3) {
        choices[0] = 1;
        choices[1] = 3;
        choices[2] = 2;
    } else {
        if (screen->unkA870 == 7) {
            choices[0] = 3;
            choices[1] = 2;
            screen->unkA870 = 0;
        } else {
            choices[0] = 1;
            choices[1] = 2;
        }
    }
    switch (choices[messageGetChoiceResult()]) {
    case 1: {
        BibleSummonConfirmationView *details = (BibleSummonConfirmationView *)screen;
        BibleAnalyzeListEntry *entries = details->entries;
        s32 index = flaggedValueHolderGetTotal(&screen->selection.holder);
        u16 raw = entries[index].id;
        s16 id = raw;
        panelSetMode3(-compendiumComputeSummonCost(id, details->mode, 0, details->rank >= 100, 0), 0);
        gameGlobalsSetMenuOpenFlag(1);
        screen->state = 4;
        screen->unk18 = 0;
        objBInitBlocks274300();
        break;
    }
    case 2:
        messageMainSetTargetFlags(0);
        gameGlobalsSetMenuOpenFlag(0);
        screen->state = 2;
        screen->unk18 = 0;
        buttonHelpSetPreset(47);
        return;
    case 3:
        flagValueSub(0x7C3, 1);
        gameGlobalsSetMenuOpenFlag(0);
        screen->state = 5;
        screen->unk18 = 0;
        objBInitBlocks274300();
        break;
    default:
        gameGlobalsSetMenuOpenFlag(0);
        screen->state = 2;
        screen->unk18 = 0;
        break;
    }
    buttonHelpSetPreset(47);
}

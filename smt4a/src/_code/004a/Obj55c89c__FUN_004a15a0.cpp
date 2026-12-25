#include "ui/UiSpriteApi.h"
#include "classes/Obj55c8d0.h"
#include "classes/Obj55c89c.h"
#include "classes/Obj422594.h"
#include "shard/S1ListMenu.h"
#include "code/Code0033.h"

struct BibleSelectionEntry {
    Vec2Int position;
    u8 data[0x84];
};

extern "C" {
s32 entryDispatchUpdate(void *, s32);
void pointConvertToFloat(SelectionRectangle *, s32, s32);
void buttonHelpSetPreset(u32);
void FUN_0032cfe0(Obj55c8d0 *);
void messageIdListSetRange(Obj55ca08 *, s32, s32, s32);

// Keep the cursor on the selected entry, then reopen touch regions after a selection changes.
}

void Obj55c89c::FUN_004a15a0()
{
    Obj55c8d0 * menu = reinterpret_cast<Obj55c8d0 *>(this);
    struct StatePair {
        StatePair(u32 state, u32 step) : state(state), step(step) {}
        u32 state;
        u32 step;
    };
    struct StateView { u8 prefix[0x14]; StatePair pair; };
    struct CountView { u8 prefix[8]; s32 count; };
    struct SelectionView {
        u8 prefix[0xFC];
        BibleSelectionEntry entries[13];
        u8 padding[0xA05C];
        s16 selectedIndex;
    };
    StateView *state = reinterpret_cast<StateView *>(menu);
    SelectionView *selection = reinterpret_cast<SelectionView *>(menu);
    s32 changed = entryDispatchUpdate(menu->unk0dc, selection->selectedIndex);
    const Vec2Int *position = &selection->entries[selection->selectedIndex].position;
    s32 y = vec2GetYInt((UiSpriteState *)position);
    s32 x = vec2GetXInt((UiSpriteState *)position);
    pointConvertToFloat(&menu->rectangle, x, y);
    if (!changed)
        return;

    struct SoundBlock { u8 prefix[0x60]; u8 hasValue; u8 variant; };
    SoundBlock *block = reinterpret_cast<SoundBlock *>(reinterpret_cast<u8 *>(menu) + 0x800);
    if (!block->hasValue)
        buttonHelpSetPreset(0x2F);
    else
        buttonHelpSetPreset(block->variant == 1 ? 0x4E : 0x4F);
    FUN_0032cfe0(menu);
    gameGlobalsSetMenuOpenFlag(0);
    state->pair = StatePair(2, 0);
    pointConvertToFloat(&menu->rectangle, 0, 0);
    Obj422594 *window = reinterpret_cast<Obj422594 *>(menu->touchSelection.unk34);
    window->initialize(&menu->flags);
    window = reinterpret_cast<Obj422594 *>(menu->touchSelection.unk34);
    window->state.set(0x1000, true);
    s32 count = reinterpret_cast<const CountView *>(&menu->flags)->count;
    count = count < 10 ? count : 10;
    messageIdListSetRange(&menu->touchSelection, 0x14, 0x40E, count);
    menu->touchSelection.soundEnabled = 1;
}
